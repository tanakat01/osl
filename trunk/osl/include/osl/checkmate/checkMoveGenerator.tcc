/* checkMoveGenerator.tcc
 */
#ifndef _CHECKMOVEGENERATOR_TCC
#define _CHECKMOVEGENERATOR_TCC

#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"

template <osl::Player P>
template <class State>
void osl::checkmate::
CheckMoveGenerator<P>::generateAttack(const State& state, CheckMoveList& out)
{
  check_assert(out.empty());
  typedef typename State::effect_state_t effect_state_t;
  const Position targetKing
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  MoveVector moves;
  {
    move_action::Store store(moves);
    move_generator::AddEffect<effect_state_t, move_action::Store>::
      template generateMoves<P>(state,targetKing,store);
  }
  
  out.reserve(moves.size());
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Ptype ptype = getPtype(moves[i]);
    const Position to = getTo(moves[i]);
    if ((ptype == KING) && state.hasEffectBy(alt(P), to)) // 自殺
      continue;
    CheckMove newMove(moves[i]);
#ifdef PAWN_CHECKMATE_SENSITIVE
    const Position from = getFrom(moves[i]);
    if (! isOffBoard(from)
	&& ((ptype == PAWN) || (ptype == ROOK) || (ptype == BISHOP))
	&& (canPromotePosition<P>(from)
	    || canPromotePosition<P>(to)))
    {
      newMove.flags = MoveFlags::NoPromote;
    }
#endif
    check_assert(std::find(moves.begin(), moves.begin()+i, moves[i]) 
		 == moves.begin()+i); // unique moves
    out.push_back(newMove);
  }
}

template <osl::Player P>
template <class State>
void osl::checkmate::
CheckMoveGenerator<P>::generateEscape(const State& state, CheckMoveList& out,
				      Move lastMove)
{
  MoveVector moves;
  {
    typedef typename State::effect_state_t effect_state_t;
    move_action::Store store(moves);
    move_generator::Escape<PlayerTraits<P>::opponent,effect_state_t,move_action::Store>::
      generateKingEscape(state, lastMove,store);
  }
  assert(out.empty());
  out.reserve(moves.size());
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move m = moves[i];
#ifdef DELAY_INTERPOSE
    const Position to = getTo(m);
    const Position from = getFrom(m);
    const Ptype ptype = getPtype(m);
    CheckMove cm(m);
    if (isOffBoard(from))
    {
      // drop の中合
      if ((ptype != PAWN)
	  && state.hasEffectBy(P, to)
	  && (! state.hasEffectBy(alt(P), to)))
	cm.flags = MoveFlags::Interpose;
    }
    else if ((ptype != PAWN)
	     && (getCapturePtype(m) == PTYPE_EMPTY)
	     && state.hasEffectBy(P, to)
	     && (! state.hasEffectNotBy(alt(P), state.getPieceOnBoard(from), to)))
    {
      // 駒を動かす中合
      cm.flags = MoveFlags::Interpose;
    }
#endif
    out.push_back(cm);
  }
}

#endif /* _CHECKMOVEGENERATOR_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
