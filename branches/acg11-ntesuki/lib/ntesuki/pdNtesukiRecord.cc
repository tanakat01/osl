#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/libertyEstimator.h"
#include <iostream>
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::
PdNtesukiRecord(signed short distance,
		const HashKey& key)
  : visited(false),
    distance(distance), key(key)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
  //std::fill(best_move.begin(), best_move.end(), NtesukiMove());
  std::fill(best_move.begin(), best_move.end(), Move::INVALID());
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

    moves.push_back(ntesuki_move);
    std::fill(best_move.begin(), best_move.end(), ntesuki_move);
    std::fill(elements.begin(), elements.end(), ProofDisproof::Checkmate());

    return;
  }

  //generate moves
  gam->generateSlow(P, state, moves);
  for (size_t i = 0; i < moves.size(); ++i)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::attackH(P, state, moves[i].getMove(),
					 proof, disproof);
    
    moves[i].setHEstimates(proof, disproof);
  }
}



template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpDefenseNode(const NumEffectState& state,
		 NtesukiDefenseMoveGenerator *gdm,
		 bool under_attack,
		 const Position& last_to)
{
  gdm->generateSlow(P, state, moves, last_to);

  for (size_t i = 0; i < moves.size(); ++i)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(PlayerTraits<P>::opponent,
					  state,
					  moves[i].getMove(),
					  proof,
					  disproof);
    moves[i].setHEstimates(proof, disproof);
  }

  if (!under_attack)
  {
    NtesukiMove pass = NtesukiMove(Move::PASS(P));
    pass.setHEstimates(1, 1);
    moves.push_back(pass);

    NtesukiMove attack_back = NtesukiMove::ATTACK_BACK();
    attack_back.setHEstimates(100, 100);
    moves.push_back(attack_back);
  }
}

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
	   << record.getBestMove(i) << "\t"
	   << record.getPdNtesukiResult(i) << "\n";
      }
      return os;
    }
  }
}
