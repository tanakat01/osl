#ifndef _EFFECTUTIL_TCC
#define _EFFECTUTIL_TCC

#include "osl/effectUtil.h"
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

#endif /* _EFFECTUTIL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
