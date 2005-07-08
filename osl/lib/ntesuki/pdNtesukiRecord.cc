#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/player.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/libertyEstimator.h"
#include <iostream>
#include <algorithm>


/* constructor
 */
static osl::ntesuki::NtesukiMove* gen_null_m() { return NULL; }
static osl::ntesuki::PdNtesukiRecord* gen_null_d() { return NULL; }

osl::ntesuki::PdNtesukiRecord::
PdNtesukiRecord(signed short distance,
		const HashKey& key,
		RecordList* same_board_list)
  : visited(false), by_simulation(false),
    distance(distance), key(key), same_board_list(same_board_list)
{
  std::fill(values_black.begin(), values_black.end(), ProofDisproof(1, 1));
  std::fill(values_white.begin(), values_white.end(), ProofDisproof(1, 1));
  std::generate(best_move_black.begin(), best_move_black.end(), gen_null_m);
  std::generate(best_move_white.begin(), best_move_white.end(), gen_null_m);
  std::generate(dominator_black.begin(), dominator_black.end(), gen_null_d);
  std::generate(dominator_white.begin(), dominator_white.end(), gen_null_d);
#if 0
  lookup_same_board_list();
#endif
}


/* see if we can set values from sameboardlist
 */
template <osl::Player P>
bool
osl::ntesuki::PdNtesukiRecord::
isBetterFor(PdNtesukiRecord* record)
{
  const PieceStand& mystand = key.getPieceStand();
  const PieceStand& opstand = record->key.getPieceStand();

  if (mystand == opstand) return false;
  return mystand.hasMoreThan<P>(opstand);
}

void
osl::ntesuki::PdNtesukiRecord::
lookup_same_board_list()
{
  for (size_t pass_left = 0; pass_left < SIZE; pass_left++)
  {
    for (RecordList::iterator it = same_board_list->begin();
	 it != same_board_list->end(); it++)
    {
      if (it->isBetterFor<BLACK>(this))
      {
	if (it->getValue<WHITE>(pass_left).isCheckmateSuccess())
	{
	  setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			   it->getBestMove<WHITE>(pass_left), &(*it), false);
	  break;
	}
	if (it->getValue<BLACK>(pass_left).isCheckmateFail())
	{
	  setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			   it->getBestMove<BLACK>(pass_left), &(*it), false);
	  break;
	}
      }
      else if (isBetterFor<BLACK>(&*it))
      {
	if (it->getValue<BLACK>(pass_left).isCheckmateSuccess())
	{
	  setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			   it->getBestMove<BLACK>(pass_left), &(*it), false);
	  break;
	}
	else if (it->getValue<WHITE>(pass_left).isCheckmateFail())
	{
	  setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			   it->getBestMove<WHITE>(pass_left), &(*it), false);
	  break;
	}
      }
    }
  }
}


/* - まず一手詰みがあるかどうか調べる
 * - ない場合は手生成をして，各手に関してコスト予想関数を呼び出す
 */
template <osl::Player P>
void osl::ntesuki::PdNtesukiRecord::
setUpAttackNode(const NumEffectState& state,
		NtesukiAttackMoveGenerator *gam,
		int pass_left,
		bool generate_move)
{
  const Player attacker = P;

  ntesuki_assert(moves<attacker>().empty());
  //first see if we have an immediate checmate
  Move check_move;

  if (ImmediateCheckmate::hasCheckmateDrop<P>(state, check_move))
  {
    NtesukiMove ntesuki_move(check_move);
    ntesuki_move.setCheck();
    ntesuki_move.setImmediateCheckmate<P>();

    moves<attacker>().push_front(ntesuki_move);
    std::fill(best_move<P>().begin(), best_move<P>().end(), &moves<P>().front());

    //const Player O = PlayerTraits<P>::opponent;
    std::fill(values<P>().begin(), values<P>().end(), ProofDisproof::Checkmate());
    //std::fill(values<O>().begin(), values<O>().end(), ProofDisproof::AttackBack());

    return;
  }

  if (!generate_move) return;
  //generate moves
  gam->generateSlow(P, state, moves<attacker>());
  for (NtesukiMoveList::iterator move_it = moves<attacker>().begin();
       move_it != moves<attacker>().end(); move_it++)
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
  const Player attacker = PlayerTraits<P>::opponent;

  ntesuki_assert(moves<attacker>().empty());
  gdm->generateSlow(P, state, moves<attacker>(), last_to);

  for (NtesukiMoveList::iterator move_it = moves<attacker>().begin();
       move_it != moves<attacker>().end(); move_it++)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(attacker,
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
    moves<attacker>().push_front(pass);
    NtesukiMove attack_back = NtesukiMove::ATTACK_BACK();
    attack_back.setHEstimates(100, 100);
    moves<attacker>().push_front(attack_back);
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
			   int pass_left,
			   bool generate_move);

    template
    void PdNtesukiRecord::
    setUpAttackNode<WHITE>(const NumEffectState& state,
			   NtesukiAttackMoveGenerator *gam,
			   int pass_left,
			   bool generate_move);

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
      os << "player:\t"  << record.key.turn() << "\n"
	 << "visited:\t"  << record.isVisited() << "\n";
      
      for(size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
      {
	os << i << "\tmove("
	   << record.getBestMove<BLACK>(i) << ")\t"
	   << record.getValue<BLACK>(i) << "\tmove("
	   << record.getBestMove<WHITE>(i) << ")\t"
	   << record.getValue<WHITE>(i) << "\n";
      }
      return os;
    }
  }
}
