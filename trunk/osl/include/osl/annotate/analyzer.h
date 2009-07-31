/* analyzer.h
 */
#ifndef OSL_ANNOTATE_ANALYZER_H
#define OSL_ANNOTATE_ANALYZER_H

#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"
#include <string>

namespace osl
{
  namespace annotate
  {
    enum Trivalent { Unknown=0, True=1, False=-1 };
    struct SharedAnalyses
    {
      Trivalent checkmate, threatmate, escape_from_check;
      SharedAnalyses()
	: checkmate(Unknown), threatmate(Unknown), escape_from_check(Unknown)
      {
      }
    };
    class Analyzer
    {
    public:
      virtual ~Analyzer();
      virtual bool match(SharedAnalyses&,
			 const NumEffectState& src, const vector<Move>& moves,
			 int last_move,
			 std::string& japanese_euc, std::string& english)=0;
    };
    class CheckmateAnalyzer : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    class ThreatmateAnalyzer : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    class CheckmateForCapture : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    class CheckmateForEscape : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    class ThreatmateIfMorePieces : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
  }
}

#endif /* OSL_ANNOTATE_ANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
