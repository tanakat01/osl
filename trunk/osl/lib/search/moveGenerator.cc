/* moveGenerator.cc
 */
#include "osl/search/moveGenerator.h"
#include "osl/search/searchState.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/sortCaptureMoves.h"
#include "osl/category/breakThreatmate.h"
#include "osl/category/analyzer/categoryMoveVector.h"
#include "osl/move_generator/capture_.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_generator/promote_.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_classifier/check_.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/eval/pieceEval.h"
#include "osl/ptypeTable.h"
#include <iostream>

// TODO
  // 1手だけ
  // 詰めろ防ぎ失敗、打歩詰めの掃除
  // sort

namespace osl
{
  namespace search
  {
    const CArray2d<MoveGenerator::generator_t, 2, MoveGenerator::FINISH> MoveGenerator::Generators = {{
      {
	0,
	&MoveGenerator::generateKingEscape<BLACK>,
	&MoveGenerator::generateBreakThreatmate<BLACK>,
	&MoveGenerator::generateCapture<BLACK>,
	0,
	&MoveGenerator::generateAll<BLACK>,
      },
      {
	0,
	&MoveGenerator::generateKingEscape<WHITE>,
	&MoveGenerator::generateBreakThreatmate<WHITE>,
	&MoveGenerator::generateCapture<WHITE>,
	0,
	&MoveGenerator::generateAll<WHITE>,
      }
    }};
    const CArray<const char *, MoveGenerator::FINISH> MoveGenerator::GeneratorNames = {{
      "INITIAL", "KING_ESCAPE", "BREAK_THREATMATE", "TACTICAL", "SENTINEL", "ALL", 
    }};
  }
}

/* ------------------------------------------------------------------------- */

osl::search::
MoveMarker::MoveMarker() : cur(1) 
{
  marker.fill(0);
}

void osl::search::
MoveMarker::clear() 
{
  ++cur;
  if (cur == 0) {
    marker.fill(0);
    cur = 1;
  }
}

bool osl::search::
MoveMarker::registerIfNew(const NumEffectState& state, Move m)
{
  uint16_t& val = marker(m.to().index(), pieceIndex(state, m));
  if (val == cur)
    return false;
  val = cur;
  return true;
}

bool osl::search::
MoveMarker::registered(const NumEffectState& state, Move m) const
{
  return false; // marker(m.to().index(), pieceIndex(state, m)) == cur;
}

/* ------------------------------------------------------------------------- */

osl::search::
MoveGenerator::MoveGenerator() : record(0) 
{
}

void osl::search::
MoveGenerator::init(int l, SimpleHashRecord *r,
		    const NumEffectState& state, Move hash_move) 
{
  assert(r);
  limit = l;
  record = r;
  cur_state = INITIAL;
  moves.clear();
  cur_index = tried = 0;

  marker.clear();
  if (! hash_move.isInvalid())
    marker.registerMove(state, hash_move);
}

void osl::search::
MoveGenerator::dump() const
{
  std::cerr << "generator " << cur_state << " index " << cur_index 
	    << " limit " << limit << " tried " << tried << "\n";
  std::cerr << moves.size() << "\n" << moves;
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
MoveGenerator::nextTacticalMoveWithGeneration(const SearchState& state) 
{	
  assert(record);
  while (true) {
    assert(cur_index >= moves.size());
    if (cur_state == KING_ESCAPE && record->is_king_in_check) {
      cur_state = FINISH;
      break;
    }
    if (++cur_state >= TACTICAL_FINISH)
      break;
    // generate
    (this->*Generators[playerToIndex(P)][cur_state])(state);
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    } 
  }
  return MoveLogProb();
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
MoveGenerator::nextMoveWithGeneration(const SearchState& state) 
{	
  assert(record);
  while (true) {
    assert(cur_index >= moves.size());
    if (++cur_state >= FINISH)
      break;
    // generate
    (this->*Generators(playerToIndex(P), cur_state))(state);
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    } 
  }
  return MoveLogProb();
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateKingEscape(const SearchState& sstate)
{
  if (! record->is_king_in_check) 
    return;
  using namespace move_action;

  const NumEffectState& state = sstate.state();
  const Piece king = state.getKingPiece<P>();
  assert(state.hasEffectBy(alt(P), king.position()));

  MoveVector src;
  Store store(src);
  move_generator::Escape<P,NumEffectState,Store>::
    generateMoves(state,king,store);

  if (src.size() == 1) {
    moves.push_back(MoveLogProb(src[0], 20));
    return;
  }

  SortCaptureMoves::sortByTakeBack(state, src);
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    int limit = 100;
    if (p->capturePtype() != PTYPE_EMPTY)
      limit = 50;
    else if (state.hasEffectBy(alt(P), p->to())
	     && (state.countEffect(P, p->to()) + p->isDrop() < 2))
      limit = 150;
    moves.push_back(MoveLogProb(*p, limit));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateBreakThreatmate(const SearchState& sstate)
{
  const NumEffectState& state = sstate.state();
  const category::CategoryEnv env(&state, limit, 0, Progress32(16),
				  record);
  category::BreakThreatmate::generate(env, moves);
  for (size_t i=0; i<moves.size(); ++i)
    marker.registerMove(state, moves[i].getMove());
}

template <osl::Player P>
osl::Piece osl::search::
MoveGenerator::findAttacked1(const NumEffectState& state) 
{  
  static const CArray<Ptype,6> ptypes = 
    {{ ROOK, BISHOP, GOLD, KNIGHT, LANCE, PAWN }};
  Piece result;

  int highest = 0;
  for (size_t i=0; i<ptypes.size(); ++i) {
    const Ptype ptype = ptypes[i];
    for (int i=Ptype_Table.getIndexMin(ptype);
	 i<Ptype_Table.getIndexLimit(ptype); ++i) {
      const Piece p = state.getPieceOf(i);
      if (! p.isOnBoardByOwner<P>())
	continue;
      if (! state.hasEffectBy(alt(P), p.position()))
	continue;
      if (abs(eval::Ptype_Eval_Table.captureValue(p.ptypeO()))
	  <= highest)
	continue;
      bool consider = (state.countEffect(P, p.position())
		       < state.countEffect(alt(P), p.position()));
      if (! consider) {
	Piece attacker
	  = EffectUtil::cheapestPiece(alt(P), state, p.position());
	if (abs(eval::Ptype_Eval_Table.captureValue(attacker.ptypeO()))
	    < abs(eval::Ptype_Eval_Table.captureValue(p.ptypeO())))
	  consider = true;
      }
      if (! consider)
	continue;
      highest = abs(eval::Ptype_Eval_Table.captureValue(p.ptypeO()));
      result = p;
    }
    if (result.isPiece()
	&& (ptype == BISHOP || ptype == GOLD))
      return result;
  }
  return result;
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateCapture(const SearchState& sstate)
{
  using namespace move_action;

  const NumEffectState& state = sstate.state();
  MoveVector src;
  Store store(src);

  MoveLogProbVector good_moves;	// XXX logProb() を駒得の変わりに使う
  Piece highest_attacked = findAttacked1<P>(state);
  if (highest_attacked.isPiece()) {
    // TODO 条件によっては利きをつけて守る
    GenerateEscape<P>::generate(state, highest_attacked, store);
    const int see_base = eval::Ptype_Eval_Table.value(highest_attacked.ptype());
    for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
      if (marker.registered(state, *p)
	  || ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
	continue;
      int see = PieceEval::computeDiffAfterMoveForRP(state, *p);
      if (see >= 0) {
	good_moves.push_back(MoveLogProb(*p, see+see_base));
      }
    }
    src.clear();
  }
  // TODO: 他に駒があれば歩を取る手は後回し
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<PlayerTraits<P>::opponent>()) {
      move_generator::Capture<P>::generate(state, p.position(), store);
    }
  }
  move_generator::Promote<P,NumEffectState,Store>::generateMoves(state, store);

  Position last_to;
  if (sstate.lastMove().isNormal())
    last_to = sstate.lastMove().to();
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (marker.registered(state, *p)
	|| ShouldPromoteCut::canIgnoreMove<P>(*p))
      continue;
    if (p->capturePtype() == PTYPE_EMPTY
	&& isMajor(p->ptype())	// 敵陣からの空なり
	&& p->from().template canPromote<P>())
      continue;
    int see = PieceEval::computeDiffAfterMoveForRP(state, *p);
    if (p->to() == last_to)
      see += 100;
    if (see > 0) {
      good_moves.push_back(MoveLogProb(*p, see));
    }
    else if (see == 0) {
      if ((isPiece(p->capturePtype()) && isMajor(p->capturePtype()))
	  || (move_classifier::Check<P>::isMember
	      (state, p->ptype(), p->from(), p->to())))
	good_moves.push_back(MoveLogProb(*p, see));	
    }
  }
  good_moves.sortByProbabilityReverse();
  for (size_t i=0; i<good_moves.size(); ++i) {
    // takeback, check
    const Move m = good_moves[i].getMove();
    int base_prob = 200;
    if (m.to() == last_to
	|| (move_classifier::Check<P>::isMember
	    (state, m.ptype(), m.from(), m.to())))
      base_prob = 50;
    moves.push_back(MoveLogProb(m, base_prob-good_moves.size()+i));
    marker.registerMove(state, m);
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const SearchState& sstate)
{
  const NumEffectState& state = sstate.state();
  const HistoryTable& history_table = sstate.historyTable();

  MoveVector src;
  GenerateAllMoves::generate(P, state, src);

  MoveLogProbVector all_moves;	// XXX logProb() を駒得の変わりに使う
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (! marker.registerIfNew(state, *p))
      continue;
    if (ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
      continue;
    int count = static_cast<int>(history_table.count(*p)/64/128); // at least 200*200 if registered
    if (count == 0) {
      const int defense = state.countEffect(alt(P), p->to()); // TODO: pins
      const int attack = state.countEffect(P, p->to())
	+ p->isDrop();
      if (defense >= attack
	  && p->ptype() != PAWN
	  && (! state.hasEffectByPtype<BISHOP>(P, p->from())
	      || ! state.hasEffectByPtype<ROOK>(P, p->from())))
	count = -100;
      // TODO: redundant drops
    }
    all_moves.push_back(MoveLogProb(*p, count));
  }
  all_moves.sortByProbabilityReverse();
  for (size_t i=0; i<all_moves.size(); ++i) {
    const Move m = all_moves[i].getMove();
    int consumption = 400;
    if (m.capturePtype() != PTYPE_EMPTY)
      consumption = 200;
    else if (! m.isDrop() && state.hasEffectBy(alt(P), m.from()))
      consumption = 300;
    if (consumption <= limit)
      moves.push_back(MoveLogProb(m, consumption));
  }
}

void osl::search::
MoveGenerator::generateAll(Player P, const SearchState& state, 
			   category::analyzer::CategoryMoveVector& out)
{
  assert(moves.size() == 0);

  for (int i=0; i<FINISH; ++i) {
    if (! Generators[playerToIndex(P)][i])
      continue;
    (this->*Generators[playerToIndex(P)][i])(state);
    out.push_front(category::analyzer::CategoryMoves(moves, GeneratorNames[i]));
    moves.clear();    
  }
  out.reverse();
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const SearchState& state, MoveLogProbVector& out) 
{
  for (MoveLogProb m = nextTacticalMove<P>(state);
       m.validMove(); m = nextTacticalMove<P>(state)) {
    out.push_back(m);
  }
  for (MoveLogProb m = nextMove<P>(state); m.validMove(); 
       m = nextMove<P>(state)) {
    out.push_back(m);
  }
}

void osl::search::
MoveGenerator::generateAll(Player P, const SearchState& state, MoveLogProbVector& out) 
{
  if (P==BLACK)
    generateAll<BLACK>(state, out);
  else
    generateAll<WHITE>(state, out);
}

namespace osl
{
  namespace search
  {
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<BLACK>(const SearchState&);
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<WHITE>(const SearchState&);

    template const MoveLogProb MoveGenerator::nextTacticalMoveWithGeneration<BLACK>(const SearchState&);
    template const MoveLogProb MoveGenerator::nextTacticalMoveWithGeneration<WHITE>(const SearchState&);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
