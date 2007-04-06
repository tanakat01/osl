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
#include "osl/eval/pieceEval.h"
#include <iostream>

// TODO
  // 1手だけ
  // 詰めろ防ぎ失敗、打歩詰めの掃除
  // sort
// killer moves
// 重複チェック
// pass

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
      "INITIAL", "KING_ESCAPE", "BREAK_THREATMATE", "CAPTURE", "SENTINEL", "ALL", 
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
void osl::search::
MoveGenerator::generateCapture(const SearchState& sstate)
{
  using namespace move_action;

  const NumEffectState& state = sstate.state();
  MoveVector src;
  Store store(src);
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<PlayerTraits<P>::opponent>()) {
      move_generator::Capture<P>::generate(state, p.position(), store);
    }
  }
  move_generator::Promote<P,NumEffectState,Store>::generateMoves(state, store);

  MoveLogProbVector good_moves;	// XXX logProb() を駒得の変わりに使う
  Position last_to;
  if (sstate.lastMove().isNormal())
    last_to = sstate.lastMove().to();
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (p->capturePtype() == PTYPE_EMPTY
	&& isMajor(p->ptype())	// 敵陣からの空なり
	&& p->from().template canPromote<P>())
      continue;
    const int see = PieceEval::computeDiffAfterMoveForRP(state, *p);
    if (see > 0) {
      good_moves.push_back(MoveLogProb(*p, see));
    }
    else if (see == 0) {
      if (p->to() == last_to
	  || (isPiece(p->capturePtype()) && isMajor(p->capturePtype()))
	  || (move_classifier::Check<P>::isMember
	      (state, p->ptype(), p->from(), p->to())))
      good_moves.push_back(MoveLogProb(*p, see));	
    }
  }
  good_moves.sortByProbabilityReverse();
  for (size_t i=0; i<good_moves.size(); ++i) {
    // takeback, check
    const Move m = good_moves[i].getMove();
    if (marker.registerIfNew(state, m)
	&& ! ShouldPromoteCut::canIgnoreMove<P>(m))
      moves.push_back(MoveLogProb(m, 201-good_moves.size()+i));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const SearchState& sstate)
{
  if (limit < 400)
    return;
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
    int count = static_cast<int>(history_table.count(*p)/64/128); // at least 100*100 if registered
    if (count == 0) {
      const int defense = state.countEffect(alt(P), p->to()); // TODO: pins
      const int attack = state.countEffect(P, p->to())
	+ p->isDrop();
      if (defense >= attack
	  && p->ptype() != PAWN
	  && (state.hasEffectByPtype<BISHOP>(P, p->from())
	      && state.hasEffectByPtype<ROOK>(P, p->from())))
	count = -100;
      // redundant drops
    }
    all_moves.push_back(MoveLogProb(*p, count));
  }
  all_moves.sortByProbabilityReverse();
  for (size_t i=0; i<all_moves.size(); ++i)
    moves.push_back(MoveLogProb(all_moves[i].getMove(), 400)); // check, addeffect, etc
}

void osl::search::
MoveGenerator::generateAll(Player P, const SearchState& state, 
			   category::analyzer::CategoryMoveVector& out)
{
  assert(moves.size() == 0);

  // TODO: for loop
  for (int i=0; i<FINISH; ++i) {
    if (! Generators[playerToIndex(P)][i])
      continue;
    (this->*Generators[playerToIndex(P)][i])(state);
    out.push_front(category::analyzer::CategoryMoves(moves, GeneratorNames[i]));
    moves.clear();    
  }
  out.reverse();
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
