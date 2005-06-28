/**
 * attackKing.h
 */
#ifndef EVAL_ENDGAME_ATTACKKING_H
#define EVAL_ENDGAME_ATTACKKING_H

#include "osl/eval/endgame/kingPieceTable.h"
#include "osl/state/simpleState.h"

namespace osl
{
  namespace eval
  {
    namespace endgame
    {
      /**
       * ∂Ã§Œ∞Ã√÷*π∂∑‚∂§Œ∞Ã√÷*ptype
       */
      class AttackKing
      {
	struct Table : public KingPieceTable
	{
	  Table();
	};
	static const Table table;
      public:
	static int valueOf(const Piece king, const Piece attacker)
	{
	  return valueOf(king, attacker.ptypeO(), attacker.position());
	}
	static int valueOf(Piece king, PtypeO ptypeo, Position position)
	{
	  assert(king.ptype() == KING);
	  if (getOwner(ptypeo) == king.owner())
	    return 0;
	  return table.valueOf(king.position(), king.owner(), 
			       position, getPtype(ptypeo));
	}
      };
    } // namespace endgame
  } // namespace endgame
} // namespace osl

#endif /* EVAL_ENDGAME_ATTACKKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
