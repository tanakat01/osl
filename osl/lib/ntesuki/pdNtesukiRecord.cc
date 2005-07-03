#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/libertyEstimator.h"
#include <iostream>
#include <algorithm>

/* constructor
 */
osl::ntesuki::PdNtesukiRecord::
PdNtesukiRecord(signed short distance,
		const HashKey& key)
  : visited(false), by_simulation(false), distance(distance), key(key)
{
  std::fill(values_black.begin(), values_black.end(), ProofDisproof(1, 1));
  std::fill(values_white.begin(), values_white.end(), ProofDisproof(1, 1));
  for (moves_t::iterator it = best_move.begin();
       it != best_move.end(); it++)
  {
    *it = NULL;
  }
}

/* - まず一手詰みがあるかどうか調べる
 * - ない場合は手生成をして，各手に関してコスト予想関数を呼び出す
 */
template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpAttackNode(const NumEffectState& state,
		NtesukiAttackMoveGenerator *gam,
		int pass_left)
{
  //first see if we have an immediate checmate
  Move check_move;

  if (ImmediateCheckmate::hasCheckmateDrop<P>(state, check_move))
  {
    NtesukiMove ntesuki_move(check_move);
    ntesuki_move.setCheck();
    ntesuki_move.setImmediateCheckmate();

    moves.push_front(ntesuki_move);
    std::fill(best_move.begin(), best_move.end(), &moves.front());

    const Player O = PlayerTraits<P>::opponent;
    std::fill(values<P>().begin(), values<P>().end(), ProofDisproof::Checkmate());
    std::fill(values<O>().begin(), values<O>().end(), ProofDisproof::NoCheckmate());

    return;
  }

  //generate moves
  gam->generateSlow(P, state, moves);
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::attackH(P, state, move_it->getMove(),
					 proof, disproof);
    
    move_it->setHEstimates(proof, disproof);
  }
}


/* ===================
 *  Call Simulation Defense
 */
template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpDefenseNode(const NumEffectState& state,
		 NtesukiDefenseMoveGenerator *gdm,
		 bool under_attack,
		 const Position& last_to)
{
  gdm->generateSlow(P, state, moves, last_to);

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(PlayerTraits<P>::opponent,
					  state,
					  move_it->getMove(),
					  proof,
					  disproof);
    move_it->setHEstimates(proof, disproof);
  }

  if (!under_attack)
  {
    NtesukiMove pass = NtesukiMove(Move::PASS(P));
    pass.setHEstimates(1, 1);
    moves.push_front(pass);

    NtesukiMove attack_back = NtesukiMove::ATTACK_BACK();
    attack_back.setHEstimates(100, 100);
    moves.push_front(attack_back);
  }
}

/* =============================================================================
 * explicit instantiation
 */
namespace osl
{
  namespace ntesuki
  {
    template
    void PdNtesukiRecord::
    setUpAttackNode<BLACK>(const NumEffectState& state,
			   NtesukiAttackMoveGenerator *gam,
			   int pass_left);

    template
    void PdNtesukiRecord::
    setUpAttackNode<WHITE>(const NumEffectState& state,
			   NtesukiAttackMoveGenerator *gam,
			   int pass_left);

    template
    void PdNtesukiRecord::
    setUpDefenseNode<BLACK>(const NumEffectState& state,
			    NtesukiDefenseMoveGenerator *gdm,
			    bool under_attack,
			    const Position& last_to);
    
    template
    void PdNtesukiRecord::
    setUpDefenseNode<WHITE>(const NumEffectState& state,
			    NtesukiDefenseMoveGenerator *gdm,
			    bool under_attack,
			    const Position& last_to);
    std::ostream&
    operator<<(std::ostream& os, const PdNtesukiRecord& record)
    {
      os << "visited:\t"  << record.isVisited() << "\n";
      
      for(size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
      {
	os << i << "\t"
	   << *record.getBestMove(i) << "\t"
	   << record.getValue<BLACK>(i) << "\t"
	   << record.getValue<WHITE>(i) << "\n";
      }
      return os;
    }
  }
}
