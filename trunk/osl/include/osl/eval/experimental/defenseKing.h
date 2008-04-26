/* defenseKing.h
 */
#ifndef OSL_EVAL_DEFENSEKING_H
#define OSL_EVAL_DEFENSEKING_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/evalTraits.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class DefenseKing
      {
      public:
	enum { min_x = 0, max_x = 5, min_y = -3, max_y = 3 };
	enum { 
	  range_x = max_x - min_x + 1,
	  range_y = max_y - min_y + 1,
	  DIM = range_x*range_y*PTYPE_SIZE 
	};
	static int eval(const NumEffectState&, const Weights&);
	static int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values)
	{
	  if (moved.ptype() == KING)
	    return eval(state, values);
	  const Player P = moved.player();
	  const Piece my_king = state.getKingPiece(P);
	  int result = last_value;
	  if (! moved.isDrop()) {
	    const int w = weight(P, index(my_king, moved.from(), moved.oldPtype()), values);
	    result -= w;
	  }
	  const int w = weight(P, index(my_king, state.getPieceOnBoard(moved.to())), values);
	  result += w;
	  if (moved.capturePtype() != PTYPE_EMPTY) {
	    const Piece op_king = state.getKingPiece(alt(P));
	    result -= weight(alt(P), index(op_king, moved.to(), moved.capturePtype()), values);
	  }
	  return result;
	}
	static int pieceValue(const NumEffectState& state, Piece p, const Weights&);
	static int index(Piece king, Piece attack)
	{
	  return index(king, attack.position(), attack.ptype());
	}
	static int index(Piece king, Position a, Ptype ptype)
	{
	  Position k = king.position();
#if 0
	  const Player P = king.owner();
	  if (P == WHITE) {
	    k = k.rotate180();
	    a = a.rotate180();
	  }
	  if (Ptype_Table.getMoveMask(ptype) == Ptype_Table.getMoveMask(GOLD))
	    ptype = GOLD;
#endif
	  return index(k, a, ptype);
	}
	static int index(Position king, Position a, Ptype ptype)
	{
	  int x = std::max((int)min_x, std::min((int)max_x, abs(king.x()-a.x()))) - min_x;
	  int y = std::max((int)min_y, std::min((int)max_y, king.y() - a.y())) - min_y;
	  return (x * range_y + y)*PTYPE_SIZE+ptype;
	}
	static int weight(Player defense, int index, const Weights& values)
	{
	  return osl::eval::delta(defense) * values.value(index);
	}
      };
      
    }
  }
}

#endif /* OSL_EVAL_DEFENSEKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
