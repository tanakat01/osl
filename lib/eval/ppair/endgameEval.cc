/* endgameEval.cc
 */
#include "osl/eval/ppair/endgameEval.h"
#include "osl/eval/ppair/piecePairRawEval.h"
#include "osl/eval/ppair/piecePairEval.tcc"
#include "osl/eval/ppair/piecePairWithStand.tcc"
#include "osl/eval/pieceEval.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <iomanip>

namespace osl
{
  namespace eval
  {
    namespace ppair
    {
      template class PiecePairEvalTableBase<EndgameTable>;
      template class PiecePairEval<PiecePairWithStand<EndgameTable>,EndgameTable>;
      template class PiecePairWithStand<EndgameTable>;
    } // namespace ppair
  } // namespace eval
} // namespace osl

osl::eval::ppair::
EndgameTable::EndgameTable()
{
}

osl::eval::ppair::
EndgameTable::~EndgameTable()
{
}


bool osl::eval::ppair::
EndgameTable::
setUp(const char *filename) const
{
  if (! PiecePairRawEval::setUp(filename))
    return false;

  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    values[i] = PiecePairRawTable::Table.value(i)
      *128/100; // scale up according to pawn value change
  }

  for (int y=1; y<=9; ++y)
  {
    for (int x=1; x<=9; ++x)
    {
      const Position position(x,y);
      for (int p=PTYPEO_MIN; p<=PTYPEO_MAX; ++p)
      {
	const PtypeO ptypeo = static_cast<PtypeO>(p);
	if (! isPiece(ptypeo))
	  continue;
	const unsigned int self_index = indexOf(position, ptypeo);
	const Ptype basic_type = unpromote(getPtype(ptypeo));
	if (basic_type == ROOK || basic_type == BISHOP || basic_type == KING)
	{
	  // 玉と大駒は駒の点数を直接
	  values[indexOf(self_index, self_index)]
	    += Ptype_Eval_Table.value(ptypeo);
	}
	else
	{
	  // 小駒の点数は位置次第
	  const Player player = getOwner(ptypeo);
	  const Player opponent = alt(player);
	  for (int king_y=1; king_y<=9; ++king_y)
	  {
	    for (int king_x=1; king_x<=9; ++king_x)
	    {
	      // ここは後で利きで置き換える
	      const int distance = abs(x-king_x) + abs(y-king_y);
	      if (distance == 0)
		continue;
	      const Position king_position(king_x, king_y);
	      const unsigned int my_king = indexOf(king_position,
						   newPtypeO(player, KING));
	      const unsigned int op_king = indexOf(king_position,
						   newPtypeO(opponent, KING));
	      int value = Ptype_Eval_Table.value(ptypeo);
	      for (int i=0; i<distance-3; ++i)
		value /= 2;
	      values[indexOf(self_index, my_king)] += value;
	      values[indexOf(self_index, op_king)] += value;
	      values[indexOf(my_king, self_index)] += value;
	      values[indexOf(op_king, self_index)] += value;
	    }
	  }
	}
      }
    }
  }
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
