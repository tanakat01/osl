#include "osl/ntesuki/dfpnNtesuki.tcc"
#include "osl/ntesuki/ntesukiSimulationSearcherProof.tcc"
#include "osl/ntesuki/ntesukiSimulationSearcherDisproof.tcc"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

typedef osl::HashEffectState state_t;
typedef osl::ntesuki::GetAttackMoves attack_move_t;
typedef osl::ntesuki::GetRichDefenseMoves defense_move_t;
typedef osl::ntesuki::GetNoMoves no_defense_move_t;

template class osl::ntesuki::
DfpnNtesukiSearcher<state_t, attack_move_t, defense_move_t>;

template class osl::ntesuki::
DfpnNtesukiSearcher<state_t, attack_move_t, no_defense_move_t>;
