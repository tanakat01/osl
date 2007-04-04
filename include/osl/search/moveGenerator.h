/* moveGenerator.h
 */
#ifndef _MOVEGENERATOR_H
#define _MOVEGENERATOR_H

#include "osl/search/simpleHashRecord.h"
#include "osl/container/moveLogProbVector.h"

namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      class CategoryMoveVector;
    }
  }
  namespace search
  {
    class MoveGenerator
    {
      enum State { INITIAL, KING_ESCAPE, BREAK_THREATMATE, CAPTURE, ALL, FINISH };
      MoveLogProbVector moves;
      State cur_state;
      size_t cur_index;
      SimpleHashRecord *record;
      int limit;
      int tried;
    public:
      MoveGenerator() : record(0) {}
      void init(int l, SimpleHashRecord *r,
		const NumEffectState&, const MoveLogProb& /*hash_move*/) 
      {
	limit = l;
	record = r;
	cur_state = INITIAL;
	moves.clear();
	cur_index = tried = 0;
      }
      /** @param P turn */
      template <Player P>
      const MoveLogProb nextMove(const NumEffectState& state) 
      {
	if (cur_index < moves.size()) {
	  ++tried;
	  return moves[cur_index++];
	}
	return nextMoveWithGeneration<P>(state);
      }
      
      template <Player P>
      const MoveLogProb nextMoveWithGeneration(const NumEffectState&) ;
      template <Player P>
      void generateKingEscape(const NumEffectState& state);
      template <Player P>
      void generateCapture(const NumEffectState& state);
      template <Player P>
      void generateAll(const NumEffectState& state);
      template <Player P>
      void generateBreakThreatmate(const NumEffectState& state);

      bool hasOnlyPass() const
      {
	// TODO make pass
	// TODO illegal move
	return moves.size() == 1 && moves[0].getMove().isPass();
      }
      int triedMoves() const { return tried; }
      void dump() const;

      // construct直後に呼ぶこと
      void generateAll(Player P, const NumEffectState& state, 
		       category::analyzer::CategoryMoveVector&);
      template <Player P>
      void generateAll(const NumEffectState& state, 
		       category::analyzer::CategoryMoveVector&);
    };
  }
}


#endif /* _MOVEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
