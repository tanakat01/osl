#include "osl/move_generator/addEffect8.h"
#include "osl/move_generator/addEffect8.tcc"
using namespace osl;

void 
move_generator::GenerateAddEffect8::
generate(Player player, const NumEffectState& state,
	 move_action::Store& store){
  assert(state.getTurn()==player);
  if(player==BLACK)
    AddEffect8<BLACK>::generate(state,store);
  else
    AddEffect8<WHITE>::generate(state,store);
}
