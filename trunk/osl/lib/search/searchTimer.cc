/* hasTimer.cc
 */
#include "osl/search/searchTimer.h"
#include <iostream>

osl::search::SearchTimer::~SearchTimer()
{
}

void osl::search::
SearchTimer::testAndUpdateNextTimeTest(int node_count)
{
  if (shared_timer->stop_all || elapsed() > shared_timer->assigned.standard.toSeconds())
    throw misc::NoMoreTime();
  MilliSeconds now = MilliSeconds::elapsed();
  shared_timer->nps = node_count / (0.1+(now - shared_timer->start_time).toSeconds());
  shared_timer->next_node_count = node_count + shared_timer->nps * 0.25;
  shared_timer->last_tested = now;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
