/* analyzer.cc
 */
#include "osl/annotate/analyzer.h"
#include "osl/checkmate/dualDfpn.h"
#include "osl/checkmate/dfpn.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/apply_move/applyMove.h"
#include "osl/record/ki2.h"
#include "osl/record/psn.h"
#include "osl/record/kanjiCode.h"
#include "osl/threatmate/mlPredictor.h"
#include "osl/eval/see.h"

const int checkmate_limit = 1000000/2;

std::ostream& osl::annotate::operator<<(std::ostream& os, Trivalent t)
{
  static const CArray<const char*,3> str = {{
      "False", "Unknown", "True",
    }};
  return os << str[t+1];
}
std::ostream& osl::annotate::operator<<(std::ostream& os, const SharedAnalyses& shared)
{
  return os << "checkmate? " << shared.checkmate
	    << " threatmate? " << shared.threatmate
	    << " escape_from_check? " << shared.escape_from_check;
}

osl::annotate::
Analyzer::~Analyzer()
{
}

osl::annotate::Trivalent osl::annotate:: 
Analyzer::isCheckmate(NumEffectState& state, Move& best_move, bool attack)
{
  checkmate::Dfpn dfpn;
  checkmate::DfpnTable table(attack ? state.getTurn() : alt(state.getTurn()));
  dfpn.setTable(&table);
  const PathEncoding path(state.getTurn());
  const ProofDisproof pdp
    = attack
    ? dfpn.hasCheckmateMove(state, HashKey(state), path, checkmate_limit, best_move)
    : dfpn.hasEscapeMove(state, HashKey(state), path, checkmate_limit*2, Move::PASS(alt(state.getTurn())));
  if (pdp.isCheckmateSuccess())
    return True;
  return pdp.isFinal() ? False : Unknown;
}



bool osl::annotate::
CheckmateAnalyzer::match(SharedAnalyses& shared,
			 const NumEffectState& src, const vector<Move>& moves,
			 int last_move,
			 std::string& japanese_euc, std::string& english)
{
  if (! src.inCheck()) 
  {
    shared.checkmate = False;
    return false;
  }
  NumEffectState s(src);
  Move dummy;
  shared.checkmate = isCheckmate(s, dummy, false);
  if (shared.checkmate != True)
    return false;
  using namespace record;
  japanese_euc += "詰みで";
  japanese_euc += (src.getTurn() == BLACK) ? K_WHITE : K_BLACK;
  japanese_euc += "の勝ち． ";
  english += (src.getTurn() == BLACK) ? "Sente" : "Gote";
  english += " can win by checkmate.  ";
  return true;
}

bool osl::annotate::
CheckmateWin::match(SharedAnalyses& shared,
			 const NumEffectState& src, const vector<Move>& moves,
			 int last_move,
			 std::string& japanese_euc, std::string& english)
{
  if (src.inCheck()) 
  {
    shared.checkmate_win = False;
    return false;
  }
  NumEffectState s(src);
  Move checkmate_move;
  shared.checkmate_win = isCheckmate(s, checkmate_move, true);
  if (shared.checkmate_win != True)
    return false;
  using namespace record;
  japanese_euc += (src.getTurn() == BLACK) ? K_WHITE : K_BLACK;
  japanese_euc += K_KING;
  japanese_euc += "は"+record::ki2::show(checkmate_move, s)+"(以下)詰み． ";
  english += (src.getTurn() == BLACK) ? "Sente" : "Gote";
  english += " wins by checkmate (" + record::psn::showXP(checkmate_move) + ").  ";
  return true;
}

bool osl::annotate:: 
EscapeFromCheck::match(SharedAnalyses& shared,
		       const NumEffectState& src, const vector<Move>& moves,
		       int last_move,
		       std::string& japanese_euc, std::string& english)
{
  shared.escape_from_check = match(src, moves, last_move) ? True : False;
  return false;
}

bool osl::annotate:: 
EscapeFromCheck::match(const NumEffectState& src, const vector<Move>& moves,
		       int last_move)
{
  if (last_move < 0) 
    return false;
  if (moves[last_move].ptype() == KING) 
  {
    if (src.hasEffectBy(src.getTurn(), moves[last_move].from()))
      return true;
    const PtypeO captured = moves[last_move].capturePtypeO();
    if (src.hasEffectFromTo(captured, moves[last_move].to(),
			    moves[last_move].from()))
      return true;
    return false;
  }
  const PieceMask pin = src.pin(alt(src.getTurn()));
  if (pin.test(src.getPieceAt(moves[last_move].to()).number()))
    return true;
  if (moves[last_move].capturePtype() != PTYPE_EMPTY)
  {
    const PtypeO captured = moves[last_move].capturePtypeO();
    if (src.hasEffectFromTo(captured, moves[last_move].to(),
			    src.getKingPosition(alt(src.getTurn()))))
      return true;
  }
  return false;
}

bool osl::annotate:: 
ThreatmateAnalyzer::match(SharedAnalyses& shared,
			  const NumEffectState& src, const vector<Move>& moves,
			  int last_move,
			  std::string& japanese_euc, std::string& english)
{
  if (src.inCheck())
  {
    shared.threatmate = False;
    return false;
  }
  NumEffectState s(src);
  s.changeTurn();
  Move threatmate_move;
  shared.threatmate = isCheckmate(s, threatmate_move, true);
  
  if (shared.threatmate != True)
  {
    threatmate::MlPredictor predictor;
    if (last_move < 0 || predictor.probability(src, moves[last_move]) < 0.6)
      return false;
    using namespace osl::record;
    japanese_euc += (src.getTurn() == BLACK) ? K_BLACK : K_WHITE;
    japanese_euc += K_KING + "は危険になってきたが";
    english += (src.getTurn() == BLACK) ? "Sente" : "Gote";
    english += "'s king seems to be in danger, ";
    if (shared.threatmate == False)
    {
      japanese_euc += "詰めろではない． ";
      english += "but is not in threatmate.  ";
    }
    else
    {
      assert(shared.threatmate == Unknown);
      japanese_euc += "詰めろではなさそう． ";
      english += "but it is unclear whether he is in threatmate.  ";
    }
    return true;
  }

  if (shared.escape_from_check == True
      && shared.checkmate_win != True)
  {
    japanese_euc += "王手を回避して，";
  }
  
  using namespace record;
  japanese_euc += (src.getTurn() == BLACK) ? K_BLACK : K_WHITE;
  japanese_euc += K_KING + "は";
  japanese_euc += record::ki2::show(threatmate_move, s) + "(以下)の詰めろ． ";
  english += (src.getTurn() == BLACK) ? "Sente" : "Gote";
  english += " is in threatmate (" + record::psn::showXP(threatmate_move) + ").  ";
  return true;
}


bool osl::annotate::
CheckmateForCapture::match(SharedAnalyses& shared,
			   const NumEffectState& src, const vector<Move>& history,
			   int last_move,
			   std::string& japanese_euc, std::string& english)
{
  if (last_move < 0 || shared.escape_from_check == True)
    return false;
  const Position last_to = history[last_move].to();
  if (! src.hasEffectBy(src.getTurn(), last_to))
    return false;
  MoveVector all, moves;
  LegalMoves::generate(src, all);
  for (size_t i=0; i<all.size(); ++i)
    if (all[i].to() == last_to)
      moves.push_back(all[i]);
  if (moves.empty())
    return false;
  int safe_count = 0, checkmate_count = 0, see_plus_checkmate_count = 0;
  for (size_t i=0; i<moves.size(); ++i) 
  {
    DualDfpn dfpn;
    NumEffectState s(src);
    ApplyMoveOfTurn::doMove(s, moves[i]);
    Move checkmate_move;
    const bool checkmate
      = dfpn.isWinningState(checkmate_limit, s, HashKey(s), PathEncoding(s.getTurn()),
			    checkmate_move, moves[i]);
    if (checkmate) 
    { 
      ++checkmate_count;
      if (See::see(src, moves[i]) > 0)
	++see_plus_checkmate_count;
    }
    else
      ++safe_count;
  }
  if (checkmate_count == 0)
    return false;
  if (safe_count == 0) 
  {
    japanese_euc += "取ると詰む． ";
    english += ((src.getTurn() == BLACK) ? "Sente" : "Gote");
    english += " cannot capture this piece.  ";
    return true;
  }
  if (see_plus_checkmate_count)
  {
    japanese_euc = "取り方によっては詰がある． ";
    english = ((src.getTurn() == BLACK) ? "Sente" : "Gote");
    english += " is in danger.  ";
    return true;
  }
  return false;
}

bool osl::annotate::
CheckmateForEscape::match(SharedAnalyses& shared,
			  const NumEffectState& src, const vector<Move>& history,
			  int last_move,
			  std::string& japanese_euc, std::string& english)
{
  if (last_move < 0)
    return false;
  const Position last_to = history[last_move].to();
  if (! src.inCheck() || src.hasEffectBy(src.getTurn(), last_to))
    return false;
  // 取れない王手
  MoveVector moves;
  LegalMoves::generate(src, moves);
  if (moves.empty())
    return false;
  int safe_count = 0, checkmate_count = 0;
  for (size_t i=0; i<moves.size(); ++i) 
  {
    // treat chuai as safe
    const Position to = moves[i].to();
    if (src.hasEffectBy(alt(src.getTurn()), to)
	&& (src.countEffect(src.getTurn(), to)
	    - (moves[i].isDrop() ? 0 : 1) == 0))
    {
      ++safe_count;
      continue;
    }

    DualDfpn dfpn;
    NumEffectState s(src);
    ApplyMoveOfTurn::doMove(s, moves[i]);
    Move checkmate_move;
    const bool checkmate
      = dfpn.isWinningState(checkmate_limit, s, HashKey(s), PathEncoding(s.getTurn()),
			    checkmate_move, moves[i]);
    if (checkmate)
      ++checkmate_count;
    else
      ++safe_count;
  }
  if (checkmate_count == 0)
    return false;
  if (safe_count == 0) 
  {
    japanese_euc += "詰み． ";	// CheckmateAnalyzer を使っていればここにはこないはず
    english += "checkmate.  ";
    return true;
  }
  japanese_euc += "応手によっては詰がある． ";
  english += ((src.getTurn() == BLACK) ? "Sente" : "Gote");
  english += " is in danger.";
  return true;
}

bool osl::annotate::
ThreatmateIfMorePieces::match(SharedAnalyses& shared,
			      const NumEffectState& src, const vector<Move>& history,
			      int last_move,
			      std::string& japanese_euc, std::string& english)
{
  if (last_move < 0)
    return false;
  if (src.inCheck() || shared.threatmate == True)
    return false;

  vector<Ptype> hand_ptype, board_ptype;
  const PieceMask effected_pieces = src.effectedMask(alt(src.getTurn())) & src.getOnBoardMask(src.getTurn());
  for (size_t i=0; i<PieceStand::order.size(); ++i) 
  {
    const Ptype ptype = PieceStand::order[i];
    DualDfpn dfpn;
    if (src.hasPieceOnStand(src.getTurn(), ptype))
    {
      NumEffectState s(src.emulateHandPiece(src.getTurn(), alt(src.getTurn()), ptype));
      s.changeTurn();
	
      Move hand_move;
      const bool threatmate
	= dfpn.isWinningState(checkmate_limit, s, HashKey(s), PathEncoding(s.getTurn()),
			      hand_move, Move::PASS(alt(s.getTurn())));
      if (threatmate)
	hand_ptype.push_back(ptype);
      continue;
    }
    mask_t m = effected_pieces.getMask(Ptype_Table.getIndex(ptype))
      & Ptype_Table.getMaskLow(ptype);
    if (! m.any()) 
      continue;

    Piece p = src.getPieceOf(m.takeOneBit());
    while (m.any() && src.hasEffectBy(p.owner(), p.position())
	   && src.selectLong(p.position(), alt(p.owner())).any())
      p = src.getPieceOf(m.takeOneBit());
    if (src.hasEffectBy(p.owner(), p.position())
	&& src.selectLong(p.position(), alt(p.owner())).any())
      continue;
    assert(p.isOnBoard());
    assert(unpromote(p.ptype()) == ptype);
    NumEffectState s(src.emulateCapture(p, alt(src.getTurn())));
    if (s.inCheck() || s.inCheck(alt(s.getTurn())))
      continue;
    s.changeTurn();
	    
    Move board_move;
    const bool threatmate
      = dfpn.isWinningState(checkmate_limit, s, HashKey(s), PathEncoding(s.getTurn()),
			    board_move, Move::PASS(alt(s.getTurn())));
    if (threatmate)
      board_ptype.push_back(ptype);
  }

  if (hand_ptype.empty() && board_ptype.empty())
    return false;

  using namespace osl::record;
  if (! hand_ptype.empty())
  {
    japanese_euc += "持駒から";
    for (size_t i=0; i<hand_ptype.size(); ++i)
      japanese_euc += ki2::show(hand_ptype[i]);
    if (hand_ptype.size() > 1)
      japanese_euc += "のいずれか";
    japanese_euc += "を渡すと";
    japanese_euc += (src.getTurn() == BLACK) ? K_BLACK : K_WHITE;
    japanese_euc += K_KING + "に詰が発生． ";
    english += (src.getTurn() == BLACK) ? "Sente" : "Gote";
    english += " would be in threatmate if ";
    english += (src.getTurn() == BLACK) ? "Gote" : "Sente";
    english += " had an extra piece of ";
    if (hand_ptype.size() > 1)
      english += "any of ";
    for (size_t i=0; i<hand_ptype.size(); ++i)
    {
      if (i && i+1 == hand_ptype.size())
	english += " and ";
      else if (i)
	english += ", ";
      english += Ptype_Table.getName(hand_ptype[i]);
    }
    english += ".  ";
  }
  if (! board_ptype.empty())
  {
    if (! hand_ptype.empty())
      japanese_euc += "あるいは";
    else
      japanese_euc += "仮に";
    japanese_euc += "質駒の";
    for (size_t i=0; i<board_ptype.size(); ++i)
      japanese_euc += ki2::show(board_ptype[i]);
    if (board_ptype.size() > 1)
      japanese_euc += "のいずれか";
    japanese_euc += "が";
    japanese_euc += (src.getTurn() == BLACK) ? K_WHITE : K_BLACK;
    japanese_euc += "の持駒であれば";
    japanese_euc += (src.getTurn() == BLACK) ? K_BLACK : K_WHITE;
    japanese_euc += K_KING + "に詰がある． ";
    const std::string turn = (src.getTurn() == BLACK) ? "Sente" : "Gote";
    english += turn;
    english += " will be in threatmate if the opponent captures ";
    if (board_ptype.size() > 1)
      english += "any of ";
    for (size_t i=0; i<board_ptype.size(); ++i)
    {
      if (i && i+1 == board_ptype.size())
	english += " and ";
      else if (i)
	english += ", ";
      english += Ptype_Table.getName(board_ptype[i]);
    }
    english += ".  ";
  }
  return true;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
