/*
 * parallelSearch.cc
 */
#include "osl/search/parallelSearch.h"
#include <bitset>
#include <iostream>
#include <time.h>

#ifndef OSL_NCPUS
#  define OSL_NCPUS 4
#endif

osl::search::ParallelSearch osl::search::parallelSearch;

osl::search::StopNow::StopNow()
  : std::runtime_error("StopNow")
{
}

/* ------------------------------------------------------------------------- */

osl::search::DecActiveHelper::DecActiveHelper(ParallelSearch & parallel_search)
  : parallel_search(parallel_search){
  parallel_search.decActives();
}
osl::search::DecActiveHelper::~DecActiveHelper(){
  parallel_search.incActives();
}

osl::search::IncActiveHelper::IncActiveHelper(ParallelSearch & parallel_search)
  : parallel_search(parallel_search){
  parallel_search.incActives();
}
osl::search::IncActiveHelper::~IncActiveHelper(){
  parallel_search.decActives();
}

osl::search::IncWaitingHelper::IncWaitingHelper(ParallelSearch & parallel_search)
  : parallel_search(parallel_search){
  parallel_search.incWaiting();
}
osl::search::IncWaitingHelper::~IncWaitingHelper(){
  parallel_search.decWaiting();
}

osl::search::DecWaitingHelper::DecWaitingHelper(ParallelSearch & parallel_search)
  : parallel_search(parallel_search){
  parallel_search.decWaiting();
}
osl::search::DecWaitingHelper::~DecWaitingHelper(){
  parallel_search.incWaiting();
}

/* ------------------------------------------------------------------------- */

osl::search::JobContent::~JobContent()
{
}

void osl::search::JobContent::waitResult()
{
  boost::mutex::scoped_lock lk(mutex);
  if (isFinished())
    return;
  DecActiveHelper decActiveHelper(parallelSearch);
  parallelSearch.makeWorkers();
  condition.wait(lk);
  parallelSearch.checkStop();
}

void osl::search::JobContent::checkStop(){
  if (must_stop_now || parallelSearch.stopping()) {
    throw StopNow();
  }
}

void osl::search::JobContent::stopNow() {
  // std::cerr << "stopped job id " << id() << "\n";
  must_stop_now=true;
  boost::mutex::scoped_lock lk(mutex);
  for (list_t::iterator p=children.begin(); p!=children.end(); ++p) {
#if 0
    if (*p) {
      if (! (*p)->stopping()) 
	(*p)->stopNow();
      p->reset();
    }
#else
    if (boost::shared_ptr<JobContent> ptr = p->lock()) {
      if (! ptr->stopping()) {
	// std::cerr << "  => stop job id " << (ptr ? ptr->id() : -1) << "\n";
	ptr->stopNow();
      }
    }
#endif
  }
}

void osl::search::JobContent::dump() const {
  std::cerr << " id " << id() << " w " << worker
	    << " f " << std::boolalpha << finished
	    << " p " << priority << " b " <<blocking
	    << " stop " << must_stop_now << " children ";
  for (list_t::const_iterator p=children.begin(); p!=children.end(); ++p) {
    if (boost::shared_ptr<JobContent> ptr = p->lock()) {
      std::cerr << "job id " << (ptr ? ptr->id() : -1) << " " 
		<< std::boolalpha << ptr->stopping() << " ";
    }
  }
  std::cerr << "\n";
}

/* ------------------------------------------------------------------------- */
osl::search::JobPool::iterator
osl::search::JobPool::getBlockingJob(uint64_t blocking)
{
  for (iterator p=jobs.begin(); p!=jobs.end(); ++p) {
    if (blocking & ~(p->getBlocking()))
      continue;
    return p;
  }
  return end();
}

osl::search::JobPool::iterator
osl::search::JobPool::getBlockingJobLeast(uint64_t blocking)
{
  iterator last_found = jobs.end();
  for (iterator p=jobs.begin(); p!=jobs.end(); ++p) {
    if (blocking & ~(p->getBlocking()))
      continue;
    last_found = p;
  }
  return last_found;
}

/* ------------------------------------------------------------------------- */
void osl::search::Worker::operator()(void) {
  th=new boost::thread();
  for (;;) {
    try{
      Job job=parent->getJob(this);
      SetCurrentJobLock lock(*this,job);
      job();
    }
    catch (StopNow& e) {
      std::cerr << "ignore StopNow at root " << threadId() << "\n";
    }
    catch (std::exception& e) {
      std::cerr << "\ncaught exception at root " << threadId() << " "
		<< e.what() << "\n";
      stopMaster();
    }
    catch (...)
    {
      std::cerr << "\ncaught unknown exception at root " << threadId() << "\n";
      stopMaster();
    }
  }
}

void osl::search::Worker::stopMaster() {
  std::cerr << "\a";
  const bool success = parent->stopMaster();
  if (! success) {
    std::cerr << "stopMaster failed in worker " << threadId()
	      << std::endl;
  }
}

void osl::search::Worker::push_back(Job job) {
  {
    boost::mutex::scoped_lock lk(parent->shared_mutex);
    job_pool->push_back(job);
  }
  parent->makeWorkers();
}

bool osl::search::Worker::pop_back_job() {
  boost::mutex::scoped_lock lk(parent->shared_mutex);
  return job_pool->pop_back();
}

bool osl::search::Worker::pop_back_job(JobContent *content) {
  boost::mutex::scoped_lock lk(parent->shared_mutex);
  return job_pool->pop_back(content);
}

void osl::search::Worker::checkStop() const {
  if (!current_job.isNull()) { // sometimes, root worker has no job
    current_job.checkStop();
  }
  else if (parallelSearch.stopping()) {
    throw StopNow();
  }
}

/* ------------------------------------------------------------------------- */

osl::search::
ParallelSearch::ParallelSearch() 
  : num_actives(1), waiting(0), num_cpus(OSL_NCPUS), master_stop_flag(0),
    verbose(false)
{
#ifdef ONE_THREAD_PER_PROC
  workers.reserve(num_cpus);
#else
  workers.reserve(num_cpus*8);
#endif
  Worker *self=new Worker(this, new boost::thread());
  addInLock(self);
  assert(self == getWorker());
}

osl::search::
ParallelSearch::~ParallelSearch()
{
  if (verbose)
    std::cerr << "ParallelSearch"
	      << " max_num_actives " << max_num_actives.value()
	      << " workers " << workers.size() << std::endl;
}

const osl::search::Job osl::search::
ParallelSearch::getJobInLock(Worker *w)
{
  int min_priority=JobContent::NotFoundPriority;
  int min_i= -1;
  for (size_t i=0;i<workers.size();i++) {
    int priority=workers[i]->getPriority();
    if (priority<min_priority) {
      min_priority=priority;
      min_i=i;
    }
  }
  if (min_i>=0) {
    Job ret=workers[min_i]->getJob(w);
    assert(!ret.isNull());
    return ret;
  }
  return Job();
}

const osl::search::Job osl::search::
ParallelSearch::getJobNonBlock(Worker *w)
{
  w->checkStop();		// may throw
  Job ret;
  {
    boost::mutex::scoped_lock lk(shared_mutex);
    ret=getJobInLock(w);
  }
  return ret;
}

const osl::search::Job osl::search::
ParallelSearch::getJobNonBlockLeast(Worker *w)
{
  w->checkStop();		// may throw
  {
    boost::mutex::scoped_lock lk(shared_mutex);
    int max_priority=-1;
    int max_i= -1;
    for (size_t i=0;i<workers.size();i++) {
      int priority=workers[i]->getPriorityMax();
      if (priority>max_priority) {
	max_priority=priority;
	max_i=i;
      }
    }
    if (max_i>=0) {
      Job ret=workers[max_i]->getJobMax(w);
      assert(!ret.isNull());
      return ret;
    }
  }
  return Job();
}

const osl::search::Job osl::search::
ParallelSearch::getJobNonBlock(Worker *w, uint64_t blocking)
{
  w->checkStop();		// may throw
  {
    boost::mutex::scoped_lock lk(shared_mutex);

    int min_priority=JobContent::NotFoundPriority;
    int min_i= -1;
    JobPool::iterator min_p;
    for (size_t i=0;i<workers.size();i++) {
      JobPool::iterator p = workers[i]->job_pool->getBlockingJob(blocking);
      if (p == workers[i]->job_pool->end())
	continue;
      int priority=p->getPriority();
      if (priority<min_priority) {
	min_priority=priority;
	min_i=i;
	min_p = p;
      }
    }
    if (min_i>=0) {
      Job ret=workers[min_i]->job_pool->getJob(w, min_p);
      assert(!ret.isNull());
      return ret;
    }
  }
  return Job();
}

const osl::search::Job osl::search::
ParallelSearch::getJobNonBlockLeast(Worker *w, uint64_t blocking)
{
  w->checkStop();		// may throw
  {
    boost::mutex::scoped_lock lk(shared_mutex);

    int max_priority=-1;
    int max_i= -1;
    JobPool::iterator max_p;
    for (size_t i=0;i<workers.size();i++) {
      JobPool::iterator p = workers[i]->job_pool->getBlockingJobLeast(blocking);
      if (p == workers[i]->job_pool->end())
	continue;
      int priority=p->getPriority();
      if (priority>max_priority) {
	max_priority=priority;
	max_i=i;
	max_p = p;
      }
    }
    if (max_i>=0) {
      Job ret=workers[max_i]->job_pool->getJob(w, max_p);
      assert(!ret.isNull());
      return ret;
    }
  }
  return Job();
}

const osl::search::Job osl::search::
ParallelSearch::getJob(Worker *w)
{
  IncWaitingHelper incWaitingHelper(parallelSearch);
  DecActiveHelper decActiveHelper(parallelSearch);
  for (;;) {
    boost::mutex::scoped_lock lk(shared_mutex);
    Job ret=getJobInLock(w);
    if (!ret.isNull())
      return ret;
    shared_condition.wait(lk);
    w->checkStop();
  }
}

osl::search::Worker* osl::search::
ParallelSearch::getWorker() {
  boost::mutex::scoped_lock lk(shared_mutex);
  boost::thread self;
  for (size_t i=0;i<workers.size();i++) {
    boost::thread* th=workers[i]->getThread();
    if (th!=0 && *th==self) 
      return workers[i];
  }
  Worker *worker=new Worker(this,new boost::thread());
  addInLock(worker);
  return worker;
}

void osl::search::
ParallelSearch::checkStop() {
  Worker *worker=getWorker();
  assert(worker!=0);
  worker->checkStop();
}

namespace osl
{
  namespace search
  {
    struct WorkerProxy 
    {
      Worker *original;
      explicit WorkerProxy(Worker *o) : original(o)
      {
      }
      void operator()()
      {
	original->operator()();
      }
    };
  }
}


void osl::search::
ParallelSearch::makeWorkers() {
  {
    boost::mutex::scoped_lock lk(shared_mutex);
#ifdef ONE_THREAD_PER_PROC
    while(thread_count.value()<num_cpus-1){
      thread_count.inc();
      incActives();
      Worker *worker=new Worker(this);
      addInLock(worker);
      new boost::thread(WorkerProxy(worker));
    }
    if (waiting.value()!=0) 
      shared_condition.notify_all();
#else
    if (waiting.value()==0) {
      if (num_actives.value()<num_cpus) {
	thread_count.inc();
	incActives();
	Worker *worker=new Worker(this);
	addInLock(worker);
	new boost::thread(*worker);
      }
    }
    else if (num_actives.value()<num_cpus) {
      notify_one();
    }
#endif
  }
  checkTime();
}

void osl::search::
ParallelSearch::checkTime() {
  if (! verbose)
    return;
  time_t new_time=time(NULL);
  if (last_time != new_time) {
    last_time=new_time;
    if (num_actives.value() != num_cpus)
      std::cerr << "num_actives=" << num_actives.value() << 
	",waiting=" << waiting.value() << std::endl;
  }
}

void osl::search::
ParallelSearch::incActives() {
  num_actives.inc();
  max_num_actives.max(num_actives.value());
  checkTime();
}
void osl::search::
ParallelSearch::decActives() {
  checkTime();
  num_actives.dec();
}
void osl::search::
ParallelSearch::incWaiting() {
  waiting.inc();
}
void osl::search::
ParallelSearch::decWaiting() {
  waiting.dec();
}


void osl::search::
ParallelSearch::waitAll() {
  if (verbose)
    std::cerr << "ParallelSearch::waitAll\n";
  struct timespec t = { 0, 100000 };
  for (;;) {
    {
      boost::mutex::scoped_lock lk(shared_mutex);
      stop_all=true;

      for (size_t i=0;i<workers.size();i++) 
	workers[i]->clearJobs();

#ifdef ONE_THREAD_PER_PROC
      const int n=1+thread_count.value()-waiting.value();
#else
      const int n=num_actives.value();
#endif
      if (n<=1) 
	break;
    }
    nanosleep(&t, 0);
  }
  stop_all=false;
  master_stop_flag = AlarmSwitch(0);
}

bool osl::search::
ParallelSearch::stopMaster()
{
  if (! master_stop_flag.notify)
  {
    std::cerr << "ParallelSearch master_stop_flag is null\n";
    return false;
  }
  *master_stop_flag.notify = Alarm::TIMEOUT;
  return true;
}

void osl::search::
ParallelSearch::reportWorkers()
{
  boost::mutex::scoped_lock lk(shared_mutex);
  std::cerr << "+++ workers\n";
  for (size_t i=0;i<workers.size();i++) {
    std::cerr << "worker " << i << " ";
    if (workers[i]->current_job.isNull()) {
      std::cerr << "null\n";
      continue;
    }
    std::cerr << std::bitset<64>(workers[i]->current_job.getBlocking())
	      << std::endl;
    std::cerr << "pool " << i << "\n";
    for (JobPool::const_iterator p=workers[i]->job_pool->jobs.begin();
	 p!=workers[i]->job_pool->jobs.end(); ++p) {
      std::cerr << p->getPriority() << " " << std::bitset<64>(p->getBlocking())
		<< "\n";
    }
  }
}

void debug()
{
  osl::search::parallelSearch.reportWorkers();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
