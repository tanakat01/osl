/* effectUtil.cc
 */
#include "osl/effect_util/effectUtil.h"
#include "osl/effect_util/effectUtil.tcc"
#include "osl/eval/pieceEval.h"
#include "osl/state/numEffectState.h"
#include <iostream>

namespace osl
{
  template Piece 
  EffectUtil::cheapestPiece(Player, const NumEffectState&, Position);
  template Piece 
  EffectUtil::promotablePiece(Player, const NumEffectState&, Position);
  template void
  EffectUtil::showEffect(const NumEffectState&, Position, std::ostream&);
  template Piece
  EffectUtil::safeCaptureNotByKing(Player, const NumEffectState&, Position);
  template void
  EffectUtil::findEffect(Player, const NumEffectState&, Position, PieceVector&);
#ifdef __APPLE__
  template Piece 
  EffectUtil::safeCaptureNotByKing<BLACK, NumEffectState>(NumEffectState const&, Position, Piece);
  template Piece 
  EffectUtil::safeCaptureNotByKing<WHITE, NumEffectState>(NumEffectState const&, Position, Piece);
#endif
}

struct osl::effect_util::EffectUtil::SelectMostValuable
{
  const SimpleState& state;
  Player target;
  Position moveFrom;
  Piece result;
  int resultValue;
  SelectMostValuable(const SimpleState& s, Player t, Position f) 
    : state(s), target(t), moveFrom(f),
      result(Piece::EMPTY()), resultValue(0)
  {
  }
  void operator()(Position pos)
  {
    if (pos == moveFrom)
      return;
    const Piece cur = state.getPieceOnBoard(pos);
    assert(cur.isPiece());
    if (cur.owner() == target)
    {
      const Ptype ptype = cur.ptype();
      const int curValue 
	= eval::Ptype_Eval_Table.getCaptureVal(newPtypeO(WHITE,ptype));
      assert(curValue > 0);
      if ((ptype != KING) && (curValue > resultValue))
      {
	result = cur;
	resultValue = curValue;
      }
    }
  }
};

osl::Piece osl::EffectUtil::
mostValuableEffectOfMoveNotKing(Player target, const SimpleState& state, Move m)
{
  SelectMostValuable selector(state, target, m.from());
  forEachEffectPieceOfMove(state, m, selector);
  return selector.result;
}

template <int N>
struct osl::effect_util::EffectUtil::SelectMostValuableN
{
  const SimpleState& state;
  Player target;
  Position moveFrom;
  CArray<Piece,N>& result;
  CArray<int,N> resultValue;
  SelectMostValuableN(const SimpleState& s, Player t, Position f,
		      CArray<Piece,N>& out)
    : state(s), target(t), moveFrom(f), result(out)
  {
    for (int i=0; i<N; ++i)
    {
      result[i] = Piece::EMPTY();
      resultValue[i] = 0;
    }
  }
  void operator()(Position pos)
  {
    if (pos == moveFrom)
      return;
    const Piece cur = state.getPieceOnBoard(pos);
    assert(cur.isPiece());
    if (cur.owner() == target)
    {
      const Ptype ptype = cur.ptype();
      const int curValue
	= eval::Ptype_Eval_Table.getCaptureVal(newPtypeO(WHITE,ptype));
      assert(curValue > 0);
      if (ptype == KING)
	return;
      for (int i=0; i<N; ++i)
      {
	if (curValue > resultValue[i])
	{
	  for (int j=i; j+1<N; ++j)
	  {
	    result[j+1] = result[j];
	    resultValue[j+1] = resultValue[j];
	  }
	  result[i] = cur;
	  resultValue[i] = curValue;
	  return;
	}
      }
    }
  }
};

void osl::EffectUtil::
mostValuableEffectOfMoveNotKing(Player target, const SimpleState& state, 
				Move m, CArray<Piece,2>& out)
{
  SelectMostValuableN<2> selector(state, target, m.from(), out);
  forEachEffectPieceOfMove(state, m, selector);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
