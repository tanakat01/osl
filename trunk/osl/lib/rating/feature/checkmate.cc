/* checkmate.cc
 */
#include "osl/rating/feature/checkmate.h"
#include "osl/apply_move/applyMove.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/neighboring8.h"

struct osl::rating::Threatmate::Helper
{
  bool *result;
  NumEffectState *state;
  void operator()(Position) 
  {
    if (state->inCheck(state->getTurn())
	|| state->inCheck(alt(state->getTurn()))) {
      result = false;
      return;
    }
    state->changeTurn();
    *result = ImmediateCheckmate::hasCheckmateMove(state->getTurn(), *state);
    state->changeTurn();
  }
};

bool osl::rating::
Threatmate::knight2Step(const NumEffectState& state, Move move, Position king) 
{
  if (move.ptype() != KNIGHT)
    return false;
  const int y = king.y() + playerToMul(state.getTurn())*4;
  if (y != move.to().y())
    return false;
  const int x = move.to().x();
  return x == king.x() || abs(king.x() - x) == 2;
}

bool osl::rating::Threatmate::isCandidate(const NumEffectState& state, Move move) 
{
  const Position king = state.getKingPosition(alt(state.getTurn()));
  if ((move.capturePtype() == PTYPE_EMPTY
       || (state.king8Info(alt(state.getTurn())).dropCandidate() == 0
	   && ! Neighboring8Direct::hasEffect(state, move.capturePtypeO(), move.to(), king)))
      && ! Neighboring8Direct::hasEffectOrAdditional(state, move.ptypeO(), move.to(), king)
      && ! Neighboring8::isNeighboring8(move.to(), king)
      && ! knight2Step(state, move, king)
      && state.selectLong(move.to(), alt(state.getTurn())).none() // todo: refinement
      && state.selectLong(move.from(), state.getTurn()).none()) // todo: refinement
    return false;
  return true;
}

bool osl::rating::Threatmate::match(const NumEffectState& cstate, Move move, 
				    const RatingEnv&) const
{
  NumEffectState& state = const_cast<NumEffectState&>(cstate);
  if (! isCandidate(cstate, move))
    return false;

  bool result = false;
  Helper helper = { &result, &state };
  ApplyMoveOfTurn::doUndoMove(state, move, helper);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
