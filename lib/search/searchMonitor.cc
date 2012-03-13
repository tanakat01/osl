/* searchMonitor.cc
 */
#include "osl/search/searchMonitor.h"

osl::search::SearchMonitor::
~SearchMonitor()
{
}

void osl::search::SearchMonitor::newDepth(int)
{
}

void osl::search::SearchMonitor::showPV(int, size_t, double, int, Move, const Move *, const Move *, const bool*, const bool*)
{
}

void osl::search::SearchMonitor::showFailLow(int, size_t, double, int, Move)
{
}

void osl::search::SearchMonitor::rootMove(Move)
{
}

void osl::search::SearchMonitor::rootFirstMove(Move cur)
{
  rootMove(cur);
}

void osl::search::SearchMonitor::timeInfo(size_t, double)
{
}

void osl::search::SearchMonitor::hashInfo(double)
{
}

void osl::search::SearchMonitor::rootForcedMove(Move)
{
}

void osl::search::SearchMonitor::rootLossByCheckmate()
{
}

void osl::search::SearchMonitor::depthFinishedNormally(int)
{
}

void osl::search::SearchMonitor::searchFinished()
{
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
