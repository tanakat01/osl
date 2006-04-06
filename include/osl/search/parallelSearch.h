#ifndef _PARALLEL_SEARCH_H
#define _PARALLEL_SEARCH_H
#include "osl/misc/lightMutex.h"
#include "osl/misc/atomicCounter.h"
#include "osl/misc/alarm.h"
#include "osl/stl/vector.h"
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include <deque>
#include <stdexcept>

namespace osl
{
  namespace search
  {
    typedef LightMutex Mutex;

    class Worker;
    class Job;
    struct StopNow : std::runtime_error
    {
      Job* job;
      explicit StopNow(Job*);
    };
    class JobContent
    {
    public:
      static const int DefaultPriority=100;
      static const int NotFoundPriority=100000;
    private:
      boost::condition condition;
      boost::mutex mutex;
      Worker* worker;
      bool finished;
      int priority;
    public:
      JobContent() : worker(0), finished(0), priority(DefaultPriority)
      {
      }
      explicit JobContent(int priority)
	: worker(0), finished(0), priority(priority)
      {
	assert(priority<NotFoundPriority);
      }
      virtual ~JobContent();
      virtual void operator()(void)=0;
      void setFinished(bool val) {
	boost::mutex::scoped_lock lk(mutex);
	finished=val;
	condition.notify_all();
      }
      bool isFinished() const{
	return finished;
      }
      void setWorker(Worker* w) { worker=w; }
      const Worker *getWorker() const { return worker; }
      void waitResult();
      int getPriority() const{
	return priority;
      }
      void setPriority(int p) {
	priority=p;
      }
      void stopNow(Job* job);
    };
    class ExitNullJobLock
    {
      boost::shared_ptr<JobContent> job_content;
    public:
      ExitNullJobLock(const boost::shared_ptr<JobContent>& job_content)
	: job_content(job_content) {}
      ~ExitNullJobLock() {
	job_content->setWorker(0);
	job_content->setFinished(true);
      }
    };
    class Job
    {
      boost::shared_ptr<JobContent> job_content;
    public:
      Job() {}
      explicit Job(const boost::shared_ptr<JobContent>& job_content) 
	: job_content(job_content) {
      }
      bool isNull() const{
	return !job_content;
      }
      void operator()(void) {
	ExitNullJobLock lock(job_content);
	assert(!isNull());
	try{
	  (*job_content)();
	}
	catch (StopNow& e) {
	  if (e.job!=this)
	    throw e;
	}
      }
      void setWorker(Worker* w) {
	job_content->setWorker(w);
      }
      void setFinished(bool val) {
	job_content->setFinished(val);
      }
      void waitResult() {
	job_content->waitResult();
      }
      int getPriority() const{
	return job_content->getPriority();
      }
      void stopNow() {
	job_content->stopNow(this);
      }
    };
    class JobPool
    {
      std::deque<Job> jobs;
    public:
      void push_back(Job job) {
	jobs.push_back(job);
      }
      bool pop_back() {
	if (jobs.empty())
	  return false;
	jobs.pop_back();
	return true;
      }
      int getPriority() const{
	if (jobs.empty()) 
	  return JobContent::NotFoundPriority;
	return jobs.front().getPriority();
      }
      /** call with shared_mutex locked */
      const Job getJob(Worker *worker) {
	if (jobs.empty()) 
	  return Job();
	Job ret=jobs.front();
	jobs.pop_front();
	ret.setWorker(worker);
	return ret;
      }
      void clear(){
	jobs.clear();
      }
    };
    class ParallelSearch;
    /**
     * 
     */
    class Worker
    {
      ParallelSearch* parent;
      boost::thread *th;
      boost::shared_ptr<JobPool> job_pool;
      boost::shared_ptr<Job*> stop_job;
      unsigned int thread_id;
    public:
      explicit Worker(ParallelSearch* parent,boost::thread* th=0) 
	: parent(parent),th(th),job_pool(new JobPool()),stop_job(new Job*(0)),
	  thread_id(static_cast<unsigned int>(-1))
      {
      }
      void operator()(void);
      /** call with shared_mutex locked */
      const Job getJob(Worker *w) {
	Job ret=job_pool->getJob(w);
	return ret;
      }
      int getPriority() const{
	return job_pool->getPriority();
      }
      boost::thread* getThread() const{
	return th;
      }
      /** shared_mutex を lock する */
      void push_back(Job job);
      /** shared_mutex を lock する */
      bool pop_back_job();
    private:
      /** shared_mutex を lock した状態で呼ぶ */
      void clearJobs();
    public:      
      /** shared_mutex を lock した状態で呼ぶ */
      void stopNowInLock(Job* job) {
	*stop_job=job;
	clearJobs();
      }
      /** shared_mutex を lock する */
      void stopNow(Job* job);
      void checkStop() {
	if (Job* to_stop = *stop_job) {
	  //*stop_job = 0;
	  throw StopNow(to_stop);
	}
      }
      void resetStopJob() {
	*stop_job=0;
      }
      unsigned int threadId() const { return thread_id; }
      friend class ParallelSearch;

      void stopMaster();
    private:
      void setThreadId(unsigned int id) { thread_id = id; }
    };

    struct DecActiveHelper{
      ParallelSearch & parallel_search;
      explicit DecActiveHelper(ParallelSearch & parallel_search);
      ~DecActiveHelper();
    };
    struct IncActiveHelper{
      ParallelSearch & parallel_search;
      explicit IncActiveHelper(ParallelSearch & parallel_search);
      ~IncActiveHelper();
    };
    struct IncWaitingHelper{
      ParallelSearch & parallel_search;
      explicit IncWaitingHelper(ParallelSearch & parallel_search);
      ~IncWaitingHelper();
    };
    struct DecWaitingHelper{
      ParallelSearch & parallel_search;
      explicit DecWaitingHelper(ParallelSearch & parallel_search);
      ~DecWaitingHelper();
    };

    class ParallelSearch
    {
      AtomicCounter num_actives;
      AtomicCounter max_num_actives;
      AtomicCounter thread_count;
      AtomicCounter waiting;
      vector<Worker*> workers;
      int num_cpus;
      time_t last_time;
      AlarmSwitch master_stop_flag;
      bool verbose;

      void checkTime();
    public:
      boost::condition shared_condition;
      boost::mutex shared_mutex;

      ParallelSearch();
      ~ParallelSearch();

      void setVerbose(bool v=true) { verbose = v; }
      void addInLock(Worker* worker) {
	workers.push_back(worker);
	worker->setThreadId(workers.size()-1);
      }
      void add(Worker* worker) {
	boost::mutex::scoped_lock lk(shared_mutex);
	addInLock(worker);
      }
      const Job getJob(Worker *w);
      const Job getJobInLock(Worker *w);
      const Job getJobNonBlock(Worker *w);
      /**
       * 現在のスレッドに相当するWorkerを返す．
       * 対応するものがない場合は，新たにallocateする．
       */
      Worker* getWorker();
      void notify_one() {
	shared_condition.notify_one();
      }
      void makeWorkers();
      void setNumCPUs(int n) {
	num_cpus=n;
      }
      int numCpus() const { return num_cpus; }
      void checkStop();
      void waitAll();

      void setMasterAlarm(AlarmSwitch alarm) { master_stop_flag = alarm; }
      bool stopMaster();
    private:
      friend class JobContent;
      friend class IncActiveHelper;
      friend class DecActiveHelper;
      friend class IncWaitingHelper;
      friend class DecWaitingHelper;
      void incActives();
      void decActives();
      void incWaiting();
      void decWaiting();
    };

    extern osl::search::ParallelSearch parallelSearch;
  } // namespace search
} // namespace osl
#endif /* _PARALLEL_SEARCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
