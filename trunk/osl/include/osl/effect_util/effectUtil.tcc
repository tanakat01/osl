#ifndef _EFFECTUTIL_TCC
#define _EFFECTUTIL_TCC

#include "osl/effect_util/effectUtil.h"
#include "osl/effect_action/selectCheapest.h"
#include "osl/effect_action/selectPromotable.h"
#include "osl/effect_action/storePiece.h"
#include "osl/move_classifier/kingOpenMove.h"
#include "osl/container/pieceVector.h"
#include <boost/static_assert.hpp>

template <class EffectState>
osl::Piece osl::effect_util::EffectUtil::
cheapestPiece(Player P, const EffectState& state, Position pos)
{
  assert(pos.isOnBoard());
  effect_action::SelectCheapest selector;
  forEachEffect(P, state, pos, selector);
  return selector.result;
}

template <class EffectState>
osl::Piece osl::effect_util::EffectUtil::
promotablePiece(Player P, const EffectState& state, 
		Position effectTarget)
{
  assert(effectTarget.isOnBoard());
  effect_action::SelectPromotable selector;
  forEachEffect(P, state, effectTarget, selector);
  return selector.result;
}

template <class EffectState>
void osl::effect_util::EffectUtil::showEffect(const EffectState& state, Position target,
				 std::ostream& os)
{
  assert(target.isOnBoard());
  PieceVector pieces;
  findEffect(BLACK, state, target, pieces);
  os << pieces;
  pieces.clear();
  findEffect(WHITE, state, target, pieces);
  os << pieces;
}

namespace osl
{
  template <bool interestEmpty, Direction Dir>
  struct CheckEffectOfMove
  {
    template <class State, class Function>
    static void checkShort(Player P, const State& s, int mask, Position from, 
			   Function& f)
    {
      BOOST_STATIC_ASSERT(! DirectionTraits<Dir>::isLong);
      if (! (mask & DirectionTraits<Dir>::mask))
	return;

      const Offset offset = (P == BLACK) 
	? DirectionPlayerTraits<Dir,BLACK>::offset()
	: DirectionPlayerTraits<Dir,WHITE>::offset();
      const Position target = from+offset;
      if (target.isOnBoard())
      {
	if (interestEmpty
	    || s.getPieceOnBoard(target).isPiece())
	  f(target);
      }
    }
    template <class State, class Function>
    static void checkLong(Player P, const State& s, int mask, Position from, 
			  Function& f)
    {
      BOOST_STATIC_ASSERT(DirectionTraits<Dir>::isLong);
      if (! (mask & DirectionTraits<Dir>::mask))
	return;

      const Offset offset = (P == BLACK) 
	? DirectionPlayerTraits<Dir,BLACK>::offset()
	: DirectionPlayerTraits<Dir,WHITE>::offset();

      Position toPos = from+offset;
      Piece toPiece = s.getPieceAt(toPos);
      while (toPiece.isEmpty())
      {
	if (interestEmpty)
	  f(toPos);		
	toPos = toPos+offset;
	toPiece = s.getPieceAt(toPos);
      }
      if (toPiece.isPiece())
      {
	f(toPos);
      }
    }
  };
} // namespace osl

template <class State, class Function, bool interestEmpty>
void osl::effect_util::EffectUtil::
forEachEffectOfMove(const State& state, Move move, Function& f)
{
  const Ptype ptype = move.ptype();
  const Player P = move.player();
  const Position from = move.to();
  const int mask = Ptype_Table.getMoveMask(ptype);
  CheckEffectOfMove<interestEmpty,UL>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,U>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,UR>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,L>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,R>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,DL>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,D>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,DR>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,UUL>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,UUR>::checkShort(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_UL>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_U>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_UR>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_L>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_R>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_DL>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_D>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<interestEmpty,LONG_DR>::checkLong(P, state, mask, from, f);
}

template <class EffectState>
struct osl::effect_util::EffectUtil::SafeCapture
{
  const EffectState& state;
  Piece safe_one;
  SafeCapture(const EffectState& s) : state(s), safe_one(Piece::EMPTY())
  {
  }
  template <Player P>
  void doAction(Piece effect_piece, Position target)
  {
    if (move_classifier::KingOpenMove<P>::isMember
	(state, effect_piece.ptype(), effect_piece.position(), target))
      return;
    safe_one = effect_piece;
  }
};

template <osl::Player P, class EffectState>
osl::Piece
osl::effect_util::EffectUtil::safeCaptureNotByKing(const EffectState& state, Position target,
				      Piece king)
{
  assert(king.owner() == P);
  assert(king.ptype() == KING);
  SafeCapture<EffectState> safe_captures(state);
  state.template forEachEffectNotBy<P>(target, king, safe_captures);
  
  return safe_captures.safe_one;
}

template <class EffectState>
void
osl::effect_util::EffectUtil::
findEffect(Player P, const EffectState& state, Position target,
	   PieceVector& out)
{
  effect_action::StorePiece store(&out);
  forEachEffect(P, state, target, store);
}

#endif /* _EFFECTUTIL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
