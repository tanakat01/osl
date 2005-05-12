#include "osl/move_generator/attackToPinned.h"
#include "osl/move_generator/attackToPinned.tcc"

void 
osl::move_generator::GenerateAttackToPinned::
generate(Player player, const NumEffectState& state,
	 move_action::Store& store){
  assert(state.getTurn()==player);
  if(player==BLACK)
    AttackToPinned<BLACK>::generate(state,store);
  else
    AttackToPinned<WHITE>::generate(state,store);
}
