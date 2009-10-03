/* usiReporter.cc
 */
#include "osl/search/usiReporter.h"
#include "osl/record/usi.h"
#include "osl/misc/lightMutex.h"
#include "osl/misc/milliSeconds.h"
#include <iostream>

void osl::search::
UsiReporter::newDepth(int depth)
{
  std::ostream& os = std::cout;
  os << "info depth " << depth << "\n";
}
void osl::search::
UsiReporter::showPV(int depth, size_t node_count, double elapsed, int value, Move cur, const Move *first, const Move *last)
{
  std::ostream& os = std::cout;
  os << "info depth " << depth << " seldepth " << last-first
     << " time " << static_cast<int>(elapsed*1000) << " score cp " << value
     << " nodes " << node_count << " nps " << node_count/elapsed;
  os << " pv " << record::usi::show(cur);
  if (cur == *first)
    ++first;
  while (first != last) {
    os << ' ' << record::usi::show(*first++);
  }
  os << "\n";
}

static osl::misc::LightMutex usi_root_move_mutex;
void osl::search::
UsiReporter::rootMove(Move cur, bool allow_frequent_display)
{
  static MilliSeconds prev;
  if (! allow_frequent_display) 
  {
    MilliSeconds now = MilliSeconds::now();
    {
      LightMutex::scoped_lock lk(usi_root_move_mutex);
      if ((now - prev).toSeconds() < 0.5)
	return;
      prev = now;
    }
  }
  std::ostream& os = std::cout;
  os << "info currmove " << record::usi::show(cur) << "\n";
}

void osl::search::
UsiReporter::timeInfo(size_t node_count, double elapsed)
{
  std::ostream& os = std::cout;
    os << "info time " << static_cast<int>(elapsed*1000)
       << " nodes " << node_count << " nps " << static_cast<int>(node_count/elapsed) << "\n";
  os << std::flush;
}

void osl::search::
UsiReporter::hashInfo(double ratio)
{
  std::ostream& os = std::cout;
    os << "info hashfull " << static_cast<int>(ratio*1000) << "\n";
  os << std::flush;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
