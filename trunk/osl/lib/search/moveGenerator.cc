/* moveGenerator.cc
 */
#include "osl/search/moveGenerator.h"
#include "osl/search/sortCaptureMoves.h"
#include "osl/category/breakThreatmate.h"
#include "osl/category/analyzer/categoryMoveVector.h"
#include "osl/move_generator/capture_.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_generator/promote_.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/search/shouldPromoteCut.h"
#include <iostream>

// TODO
  // 1手だけ
  // 詰めろ防ぎ失敗、打歩詰めの掃除
  // sort
// killer moves
// 重複チェック
// pass

void osl::search::
MoveGenerator::dump() const
{
  std::cerr << "generator " << cur_state << " index " << cur_index 
	    << " limit " << limit << " tried " << tried << "\n";
  std::cerr << moves.size() << "\n" << moves;
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
MoveGenerator::nextMoveWithGeneration(const NumEffectState& state) 
{	
  assert(record);
  switch (cur_state) {
  case INITIAL:
    generateKingEscape<P>(state);
    // fall through
    cur_state = KING_ESCAPE;
    assert(cur_index == 0);
  case KING_ESCAPE:
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    } else if (record->is_king_in_check) {
      cur_state = FINISH;
      goto no_more_move;
    }
    // fall through
    generateBreakThreatmate<P>(state);    
    cur_state = BREAK_THREATMATE;
  case BREAK_THREATMATE:
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    }
    // fall through
    generateCapture<P>(state);
    cur_state = CAPTURE;
  case CAPTURE:
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    }
    if (limit >= 400)
      generateAll<P>(state);
    // fall through
    cur_state = ALL;
  case ALL:
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    }
  default:
    cur_state = FINISH;
    ;
  }
no_more_move:
  return MoveLogProb();
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateKingEscape(const NumEffectState& state)
{
  if (! record->is_king_in_check) 
    return;
  using namespace move_action;

  const Piece king = state.getKingPiece<P>();
  assert(state.hasEffectBy(alt(P), king.position()));

  MoveVector src;
  Store store(src);
  move_generator::Escape<P,NumEffectState,Store>::
    generateMoves(state,king,store);

  SortCaptureMoves::sortByTakeBack(state, src);
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    moves.push_back(MoveLogProb(*p, 100));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateBreakThreatmate(const NumEffectState& state)
{
  const category::CategoryEnv env(&state, limit, 0, Progress32(16),
				  record);
  category::BreakThreatmate::generate(env, moves);
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateCapture(const NumEffectState& state)
{
  using namespace move_action;
  MoveVector src;
  Store store(src);
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoardByOwner<PlayerTraits<P>::opponent>()) {
      move_generator::Capture<P>::generate(state, p.position(), store);
    }
  }
  move_generator::Promote<P,NumEffectState,Store>::generateMoves(state, store);
  SortCaptureMoves::sortByTakeBack(state, src);
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (! ShouldPromoteCut::canIgnoreMove<P>(*p))
      moves.push_back(MoveLogProb(*p, 200));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const NumEffectState& state)
{
  MoveVector src;
  GenerateAllMoves::generate(P, state, src);
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (p->capturePtype() != PTYPE_EMPTY || p->isPromote())
      continue;
    if (ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
      continue;
    moves.push_back(MoveLogProb(*p, 400));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const NumEffectState& state, 
			   category::analyzer::CategoryMoveVector& out)
{
  assert(moves.size() == 0);

  // TODO: for loop
  generateKingEscape<P>(state);
  out.push_front(category::analyzer::CategoryMoves(moves, "KING_ESCAPE"));
  moves.clear();

  generateBreakThreatmate<P>(state);
  out.push_front(category::analyzer::CategoryMoves(moves, "BREAK_THREATMATE"));
  moves.clear();

  generateCapture<P>(state);
  out.push_front(category::analyzer::CategoryMoves(moves, "CAPTURE"));
  moves.clear();

  generateAll<P>(state);
  out.push_front(category::analyzer::CategoryMoves(moves, "ALL"));
  moves.clear();
  
  out.reverse();
}

void osl::search::
MoveGenerator::generateAll(Player P, const NumEffectState& state, 
			   category::analyzer::CategoryMoveVector& out)
{
  if (P == BLACK)
    generateAll<BLACK>(state, out);
  else
    generateAll<WHITE>(state, out);
}

namespace osl
{
  namespace search
  {
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<BLACK>(const NumEffectState&);
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<WHITE>(const NumEffectState&);

    template void MoveGenerator::generateKingEscape<BLACK>(const NumEffectState&);
    template void MoveGenerator::generateKingEscape<WHITE>(const NumEffectState&);

    template void MoveGenerator::generateCapture<BLACK>(const NumEffectState&);
    template void MoveGenerator::generateCapture<WHITE>(const NumEffectState&);

    template void MoveGenerator::generateAll<BLACK>(const NumEffectState&);
    template void MoveGenerator::generateAll<WHITE>(const NumEffectState&);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
