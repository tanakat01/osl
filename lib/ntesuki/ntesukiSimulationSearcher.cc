#include "osl/ntesuki/ntesukiSimulationSearcherProof.tcc"
#include "osl/ntesuki/ntesukiSimulationSearcherDisproof.tcc"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

namespace osl
{
  typedef HashEffectState state_t;

  namespace ntesuki
  {
    typedef GetAttackMoves attack_move_t;
    typedef GetRichDefenseMoves defense_move_t;
    typedef GetNoMoves no_defense_move_t;

    template class NtesukiSimulationSearcher<state_t, attack_move_t, defense_move_t>;
    template class NtesukiSimulationSearcher<state_t, attack_move_t, no_defense_move_t>;
    template void 
    osl::ntesuki::NtesukiSimulationSearcher<
      osl::hash::HashState<osl::effect::NumSimpleEffect<osl::state::PawnMaskState> >,
      osl::ntesuki::GetAttackMoves,
      osl::ntesuki::GetRichDefenseMoves
      >
    ::attackForDisproof<(osl::Player)0>
    (osl::hash::HashKey const&, osl::hash::HashKey const&, unsigned int, unsigned short);

    template void 
    osl::ntesuki::NtesukiSimulationSearcher<
      osl::hash::HashState<osl::effect::NumSimpleEffect<osl::state::PawnMaskState> >,
      osl::ntesuki::GetAttackMoves,
      osl::ntesuki::GetRichDefenseMoves
      >
    ::attackForDisproof<(osl::Player)-1>
    (osl::hash::HashKey const&, osl::hash::HashKey const&, unsigned int, unsigned short);

    template void
    osl::ntesuki::NtesukiSimulationSearcher<
      osl::hash::HashState<osl::effect::NumSimpleEffect<osl::state::PawnMaskState> >,
      osl::ntesuki::GetAttackMoves,
      osl::ntesuki::GetRichDefenseMoves
      >
    ::attackForProof<(osl::Player)0>
    (osl::hash::HashKey const&, osl::hash::HashKey const&, unsigned int, unsigned short);

    template void
    osl::ntesuki::NtesukiSimulationSearcher<
      osl::hash::HashState<osl::effect::NumSimpleEffect<osl::state::PawnMaskState> >,
      osl::ntesuki::GetAttackMoves,
      osl::ntesuki::GetRichDefenseMoves
      >
    ::attackForProof<(osl::Player)-1>
    (osl::hash::HashKey const&, osl::hash::HashKey const&, unsigned int, unsigned short);
  }
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
