/* hasTimer.cc
 */
#include "osl/search/searchTimer.h"
#include "osl/search/usiReporter.h"
#include <iostream>

osl::search::SearchTimer::~SearchTimer()
{
}

void osl::search::
SearchTimer::testAndUpdateNextTimeTest(uint64_t node_count)
{
  SCOPED_LOCK(lk,shared_timer->mutex);
  if (shared_timer->next_node_count > node_count)
    return;
  const double elapsed = this->elapsed();
  if (elapsed > shared_timer->assigned.max.toSeconds()
      || (shared_timer->stable && elapsed > shared_timer->assigned.standard.toSeconds())
      || node_count > shared_timer->node_count_hard_limit) {
    shared_timer->stop_all = true;
    throw misc::NoMoreTime();
  }
  MilliSeconds now = MilliSeconds::now();
  shared_timer->nps = node_count / (0.1+(now - shared_timer->start_time).toSeconds());
  const double period =
    (shared_timer->node_count_hard_limit != std::numeric_limits<uint64_t>::max())
    ? 0.01 : 0.25;
  shared_timer->next_node_count = node_count + static_cast<int>(shared_timer->nps * period);
  shared_timer->last_tested = now;
  static int skip = 0;
  if (++skip % 5 == 0) {
    const double memory_use_ratio = OslConfig::memoryUseRatio();
    if (memory_use_ratio > 0.9) {
      shared_timer->stop_all = true;
      throw NoMoreMemory();
    }
#ifndef MINIMAL
    if (OslConfig::usiMode()) {
      UsiReporter::timeInfo(node_count, elapsed);
      UsiReporter::hashInfo(memory_use_ratio);
    }
#endif
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
