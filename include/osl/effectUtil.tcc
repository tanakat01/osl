#ifndef _EFFECTUTIL_TCC
#define _EFFECTUTIL_TCC

#include "osl/effectUtil.h"
#include "osl/pieceEval.h"
#include <boost/static_assert.hpp>
struct osl::EffectUtil::SelectCheapest
{
  Piece result;
  int value;
  SelectCheapest()
    : result(PIECE_EMPTY), value(PtypeEvalTraits<KING>::val+1)
  {
  }
  template <Player P>
  void doAction(Piece cur, Position)
  {
    const int curValue = ptypeEvalTable.getVal(getPtype(cur));
    if (curValue < value)
    {
      result = cur;
      value = curValue;
    }
  }
  bool done() const{ return false; }
};

template <class EffectState>
osl::Piece osl::EffectUtil::
cheapestPiece(Player P, const EffectState& state, Position pos)
{
  assert(isOnBoard(pos));
  SelectCheapest selector;
  forEachEffect(P, state, pos, selector);
  return selector.result;
}

struct osl::EffectUtil::SelectPromotable
{
  Piece result;
  SelectPromotable() : result(PIECE_EMPTY)
  {
  }
  template <Player P>
  void doAction(Piece cur, Position)
  {
    if (canPromote(getPtype(cur)))
      result = cur;
  }
};

template <class EffectState>
osl::Piece osl::EffectUtil::
promotablePiece(Player P, const EffectState& state, 
		Position effectTarget)
{
  assert(isOnBoard(effectTarget));
  SelectPromotable selector;
  forEachEffect(P, state, effectTarget, selector);
  return selector.result;
}

struct osl::EffectUtil::ShowEffect
{
  std::ostream& os;
  ShowEffect(std::ostream& o) : os(o)
  {
  }
  template <Player P>
  void doAction(Piece cur, Position)
  {
    os << cur << "\n";
  }
};

template <class EffectState>
void osl::EffectUtil::showEffect(const EffectState& state, Position target,
				 std::ostream& os)
{
  assert(isOnBoard(target));
  ShowEffect printer(os);
  forEachEffect(BLACK, state, target, printer);
  forEachEffect(WHITE, state, target, printer);
}

namespace osl
{
  template <Direction Dir>
  struct CheckEffectOfMove
  {
    template <class Function>
    static void checkShort(Player P, int mask, Position from, Function& f)
    {
      BOOST_STATIC_ASSERT(! DirectionTraits<Dir>::isLong);
      if (! (mask & DirectionTraits<Dir>::mask))
	return;

      const Offset offset = (P == BLACK) 
	? DirectionPlayerTraits<Dir,BLACK>::offset
	: DirectionPlayerTraits<Dir,WHITE>::offset;
      const Position target = from+offset;
      if (isOnBoard(target))
	f(target);
    }
    template <class State, class Function>
    static void checkLong(Player P, const State& s, int mask, Position from, 
			  Function& f)
    {
      BOOST_STATIC_ASSERT(DirectionTraits<Dir>::isLong);
      if (! (mask & DirectionTraits<Dir>::mask))
	return;

      const Offset offset = (P == BLACK) 
	? DirectionPlayerTraits<Dir,BLACK>::offset
	: DirectionPlayerTraits<Dir,WHITE>::offset;

      Position toPos = from+offset;
      Piece toPiece = s.getPieceAt(toPos);
      while (isEmpty(toPiece))
      {
	f(toPos);
	toPos = toPos+offset;
	toPiece = s.getPieceAt(toPos);
      }
      if (isPiece(toPiece))
      {
	f(toPos);
      }
    }
  };
} // namespace osl

template <class State, class Function>
void osl::EffectUtil::
forEachEffectOfMove(const State& state, Move move, Function& f)
{
  const Ptype ptype = getPtype(move);
  const Player P = getPlayer(move);
  const Position from = getTo(move);
  const int mask = ptypeTable.getMoveMask(ptype);
  CheckEffectOfMove<UL>::checkShort(P, mask, from, f);
  CheckEffectOfMove<U>::checkShort(P, mask, from, f);
  CheckEffectOfMove<UR>::checkShort(P, mask, from, f);
  CheckEffectOfMove<L>::checkShort(P, mask, from, f);
  CheckEffectOfMove<R>::checkShort(P, mask, from, f);
  CheckEffectOfMove<DL>::checkShort(P, mask, from, f);
  CheckEffectOfMove<D>::checkShort(P, mask, from, f);
  CheckEffectOfMove<DR>::checkShort(P, mask, from, f);
  CheckEffectOfMove<UUL>::checkShort(P, mask, from, f);
  CheckEffectOfMove<UUR>::checkShort(P, mask, from, f);
  CheckEffectOfMove<LONG_UL>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_U>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_UR>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_L>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_R>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_DL>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_D>::checkLong(P, state, mask, from, f);
  CheckEffectOfMove<LONG_DR>::checkLong(P, state, mask, from, f);
}


#endif /* _EFFECTUTIL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
