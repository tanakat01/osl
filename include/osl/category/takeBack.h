/* takeBack.h
 */
#ifndef _TAKEBACK_H
#define _TAKEBACK_H

namespace osl
{
  namespace category
  {
	
    struct TakeBack
    {
      bool isInCategory(const NumEffectState& state, Move move,
			const vector<Move>& moves, int index)
      {
	Move lastMove=moves[index-1];
	return getTo(lastMove)==getTo(move);
      }
      void generate(const State&, int, MoveLogProbVector&)
      {
	MoveVector rawMoves;
	StoreMoveAction store(rawMoves);

	GenerateCaptureMoves<effect_state_t,StoreMoveAction>::
	  generateMoves(state.getTurn(),state,to,store);
      }
    };

  } // namespace category
} // namespace osl

#endif /* _TAKEBACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
