/* searchMonitor.cc
 */
#include "osl/search/searchMonitor.h"

osl::search::SearchMonitor::
~SearchMonitor()
{
}

void osl::search::SearchMonitor::newDepth(int depth)
{
}

void osl::search::SearchMonitor::showPV(int depth, size_t node_count, double elapsed, int value, Move cur, const Move *first, const Move *last)
{
}

void osl::search::SearchMonitor::rootMove(Move cur)
{
}

void osl::search::SearchMonitor::rootFirstMove(Move cur)
{
  rootMove(cur);
}

void osl::search::SearchMonitor::timeInfo(size_t node_count, double elapsed)
{
}

void osl::search::SearchMonitor::hashInfo(double ratio)
{
}

void osl::search::SearchMonitor::rootForcedMove(Move)
{
}

void osl::search::SearchMonitor::rootLossByCheckmate()
{
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
