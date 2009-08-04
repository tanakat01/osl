/* analyzer.h
 */
#ifndef OSL_ANNOTATE_ANALYZER_H
#define OSL_ANNOTATE_ANALYZER_H

#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"
#include <string>
#include <iosfwd>

namespace osl
{
  namespace annotate
  {
    enum Trivalent { Unknown=0, True=1, False=-1 };
    struct SharedAnalyses
    {
      Trivalent checkmate, checkmate_win, threatmate, escape_from_check;
      SharedAnalyses()
	: checkmate(Unknown), checkmate_win(Unknown), threatmate(Unknown), escape_from_check(Unknown)
      {
      }
    };
    std::ostream& operator<<(std::ostream&, Trivalent);
    std::ostream& operator<<(std::ostream&, const SharedAnalyses&);
    class Analyzer
    {
    public:
      virtual ~Analyzer();
      virtual bool match(SharedAnalyses&,
			 const NumEffectState& src, const vector<Move>& moves,
			 int last_move,
			 std::string& japanese_euc, std::string& english)=0;

      static Trivalent isCheckmate(NumEffectState& state, Move& best_move, bool attack=true);
    };
    /** 指した王手が正解で詰み */
    class CheckmateAnalyzer : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    /** 手番側が正しく指せば詰み */
    class CheckmateWin : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
    };
    class EscapeFromCheck : public Analyzer
    {
    public:
      bool match(SharedAnalyses&,
		 const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 std::string& japanese_euc, std::string& english);
      static bool match(const NumEffectState& src, const vector<Move>& moves,
			int last_move);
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
