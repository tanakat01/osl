#ifndef _GENERATE_ADD_EFFECT8_DEFENSE_H
#define _GENERATE_ADD_EFFECT8_DEFENSE_H
#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_action/store.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    /**
     * 玉の 8近傍に利きをつける手を生成
     * - 玉自身が動く手も生成
     * - 自殺手は生成しない
     */
    template <Player P>
    struct AddEffect8Defense
    {
      static void generateTo(const NumEffectState& state,
			     Position p,
			     move_action::Store action)
      {
	if (!p.isOnBoard()) return;
	GenerateAddEffect<false>::generate<NumEffectState>(P, state, p, action);
      }

      static void generate(const NumEffectState& state, move_action::Store& action)
      {
	const Position position_king = state.template getKingPosition<P>();
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(UL),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(U),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(UR),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(L),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(R),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(DL),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(D),
		   action);
	generateTo(state,
		   position_king + Board_Table.getOffsetForBlack(DR),
		   action);
	action.moves->unique();
      }
    };
  }
} // namespace osl

#endif /* _GENERATE_ADD_EFFECT8_DEFENSE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
