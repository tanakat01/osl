#include "osl/annotate/facade.h"
#include "osl/annotate/analyzer.h"
#include "osl/progress/ml/newProgress.h"
#include <boost/ptr_container/ptr_vector.hpp>

bool osl::annotate::
match(const NumEffectState& src, const vector<Move>& moves,
      int last_move,
      std::string& japanese_euc, std::string& english)
{
  static boost::ptr_vector<Analyzer> analyzers;
  static bool initialized = false;
  if (! initialized) 
  {
    analyzers.push_back(new CheckmateAnalyzer);
    analyzers.push_back(new CheckmateWin);
    analyzers.push_back(new EscapeFromCheck);
    analyzers.push_back(new CheckmateForCapture);
    analyzers.push_back(new ThreatmateAnalyzer);
    analyzers.push_back(new CheckmateForEscape);
    analyzers.push_back(new ThreatmateIfMorePieces);
    progress::ml::NewProgress::setUp();
    initialized = true;
  }
  bool match = false;
  SharedAnalyses shared;
  for (size_t i=0; i<analyzers.size(); ++i)
  {
    match |= analyzers[i].match(shared, src, moves, last_move, japanese_euc, english);
    if (shared.checkmate == True)
      break;
  }
  return match;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
