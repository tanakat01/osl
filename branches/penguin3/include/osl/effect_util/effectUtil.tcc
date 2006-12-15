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
  namespace effect_util
  {
    template <osl::Player P, bool InterestEmpty, Direction Dir>
    struct TestEffectOfMove
    {
      template <class State, class Function>
      static void testShort(const State& s, int mask, Position from, 
			    Function& f)
      {
	BOOST_STATIC_ASSERT(! DirectionTraits<Dir>::isLong);
	if (! (mask & DirectionTraits<Dir>::mask))
	  return;

	const Offset offset = DirectionPlayerTraits<Dir,P>::offset();
	const Position target = from+offset;
	const Piece piece = s.getPieceAt(target);
	if (piece.isEdge())
	  return;
	if (InterestEmpty || (! piece.isEmpty()))
	  f(target);
      }
      template <class State, class Function>
      static void testLong(const State& s, int mask, Position from, 
			    Function& f)
      {
	BOOST_STATIC_ASSERT(DirectionTraits<Dir>::isLong);
	if (! (mask & DirectionTraits<Dir>::mask))
	  return;

	const Offset offset = DirectionPlayerTraits<Dir,P>::offset();

	Position target = from+offset;
	Piece piece = s.getPieceAt(target);
	while (piece.isEmpty())
	{
	  if (InterestEmpty)
	    f(target);		
	  target = target+offset;
	  piece = s.getPieceAt(target);
	}
	if (piece.isPiece())
	{
	  f(target);
	}
      }
    };
  } // namespace effect_util
} // namespace osl

template <osl::Player P, class State, class Function, bool InterestEmpty>
void osl::effect_util::EffectUtil::
forEachEffectOfPtypeO(const State& state, Position from, Ptype ptype,
		      Function& f)
{
  const int mask = Ptype_Table.getMoveMask(ptype);
  TestEffectOfMove<P,InterestEmpty,UL>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,U>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,UR>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,L>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,R>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,DL>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,D>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,DR>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,UUL>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,UUR>::testShort(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_UL>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_U>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_UR>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_L>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_R>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_DL>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_D>::testLong(state, mask, from, f);
  TestEffectOfMove<P,InterestEmpty,LONG_DR>::testLong(state, mask, from, f);
}

template <class State, class Function, bool InterestEmpty>
void osl::effect_util::EffectUtil::
forEachEffectOfPtypeO(const State& state, Position from, PtypeO ptypeo,
		      Function& f)
{
  const Player P = getOwner(ptypeo);
  if (P == BLACK)
    forEachEffectOfPtypeO<BLACK,State,Function,InterestEmpty>
      (state, from, getPtype(ptypeo), f);
  else
    forEachEffectOfPtypeO<WHITE,State,Function,InterestEmpty>
      (state, from, getPtype(ptypeo), f);
}

template <class State, class Function, bool InterestEmpty>
void osl::effect_util::EffectUtil::
forEachEffectOfMove(const State& state, Move move, Function& f)
{
  const PtypeO ptypeo = move.ptypeO();
  const Position from = move.to();
  forEachEffectOfPtypeO<State,Function,InterestEmpty>(state, from, ptypeo, f);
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

template<osl::Player P>
bool
osl::effect_util::EffectUtil::isOpenAttackMove(const SimpleState& state, Position target,Position from, Position to)
{
  assert(P==state.getTurn());
  assert(!from.isPieceStand());
  assert(!target.isPieceStand());
  Offset offset=Board_Table.getShortOffsetNotKnight(Offset32(target,from));
  if(offset.zero() ||
     offset==Board_Table.getShortOffsetNotKnight(Offset32(target,to)))
    return false;
  if(!state.isEmptyBetween(from,target,offset,false)) return false;
  Position pos=from;
  Piece p;
  for(pos-=offset;(p=state.getPieceAt(pos)).isEmpty();pos-=offset){
    assert(pos.isOnBoard());
  }
  if (!p.isOnBoardByOwner<P>())
    return false;
  return Ptype_Table.getEffect(p.ptypeO(),pos,target).hasEffect();
}

template<osl::Player P>
bool
osl::effect_util::EffectUtil::isAddEffectMove(const SimpleState& state, Position target,Move move)
{
  assert(P==state.getTurn());
  assert(P==move.player());
  PtypeO ptypeo=move.ptypeO();
  Position to=move.to();
  if(state.hasEffectFromTo(ptypeo,to,target)) return true;
  if(isOpenAttackMove<P>(state,target,move.from(),move.to())) return true;
  return false;
}

#endif /* _EFFECTUTIL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
