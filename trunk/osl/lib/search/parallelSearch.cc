/*
 * parallelSearch.cc
 */
#include "osl/search/parallelSearch.h"
#include <iostream>
#include <time.h>

#ifndef OSL_NCPUS
#  define OSL_NCPUS 4
#endif

#ifdef OSL_SMP
osl::search::ParallelSearch osl::search::parallelSearch;
#endif

osl::search::JobContent::~JobContent()
{
}

void osl::search::JobContent::waitResult()
{
  boost::mutex::scoped_lock lk(mutex);
  if (isFinished())
    return;
  parallelSearch.decActives();
  parallelSearch.makeWorkers();
  condition.wait(lk);
  parallelSearch.incActives();
}

void osl::search::JobContent::stopNow(Job* job)
{
  if (worker)
    worker->stopNow(job);
}

/* ------------------------------------------------------------------------- */
void osl::search::Worker::operator()(void) {
  th=new boost::thread();
  for (;;) {
    Job job=parent->getJob(this);
    job();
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

/* ------------------------------------------------------------------------- */

osl::search::
ParallelSearch::ParallelSearch() 
  : num_actives(1), waiting(0), num_cpus(OSL_NCPUS)
{
  workers.reserve(num_cpus*2);
}

osl::search::
ParallelSearch::~ParallelSearch()
{
  std::cerr << "ParallelSearch"
	    << " max_num_actives " << max_num_actives.value()
	    << " workers " << workers.size() << std::endl;
}

const osl::search::Job osl::search::
ParallelSearch::getJob(Worker *w)
{
  boost::mutex::scoped_lock lk(shared_mutex);
  waiting++;
  decActives();
  for (;;) {
    int minPriority=JobContent::NotFoundPriority;
    int min_i= -1;
    for (size_t i=0;i<workers.size();i++) {
      int priority=workers[i]->getPriority();
      if (priority<minPriority) {
	minPriority=priority;
	min_i=i;
      }
    }
    if (min_i>=0) {
      Job ret=workers[min_i]->getJob(w);
      assert(!ret.isNull());
      waiting--;
      incActives();
      return ret;
    }
    shared_condition.wait(lk);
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
  workers.push_back(worker);
  return worker;
}

void osl::search::
ParallelSearch::checkStop() {
  Worker *worker=getWorker();
  assert(worker!=0);
  worker->checkStop();
}

void osl::search::
ParallelSearch::makeWorkers() {
  boost::mutex::scoped_lock lk(shared_mutex);
  if (waiting==0) {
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
  checkTime();
}

void osl::search::
ParallelSearch::checkTime() {
  time_t new_time=time(NULL);
  if (last_time != new_time) {
    last_time=new_time;
    std::cerr << "num_actives=" << num_actives.value() << std::endl;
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
  num_actives.dec();
  checkTime();
}

void osl::search::
ParallelSearch::waitAll() {
  // XXX: FIXME
  struct timespec t = { 0, 100000 };
  while (num_actives.value() > 1)
    nanosleep(&t, 0);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
