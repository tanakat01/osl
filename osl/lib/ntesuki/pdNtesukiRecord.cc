#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/player.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/libertyEstimator.h"
#include <iostream>
#include <algorithm>

#define USE_DOMINANCE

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
#ifdef USE_DOMINANCE
  lookup_same_board_list();
#endif
}

/* set result
 *  also propagte values to deeper threats if checkmate success
 *  P is the attacker
 */
template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
      setResult(int i,
		const PdNtesukiResult& r,
		NtesukiMove *m,
		const PdNtesukiRecord* d,
		bool bs)
{
  ntesuki_assert(!values<P>()[i].isFinal());
  ntesuki_assert(!best_move<P>()[i]);

  by_simulation = bs;

  const Player O = PlayerTraits<P>::opponent;
  if (r.isFinal())
  {
    value_before_final = values<P>()[i];//remember the last pdp for latter use
  }
  
  if (r.isCheckmateSuccess())
  {
#ifdef USE_DOMINANCE
    if (!d)
    {
      propagate_same_board_list<P>(i);
    }
#endif
    for (unsigned int j = i; j < SIZE; j++)
    {
      values<P>   ()[j] = r;
      best_move<P>()[j] = m;
      dominator<P>()[j] = d;

      if (!values<O>()[j].isCheckmateFail())
      {
	ntesuki_assert(!values<O>()[j].isCheckmateSuccess());

	if (d)
	{
	  ntesuki_assert(d->getValue<O>(j).isCheckmateFail());
	  values<O>   ()[j] = d->getValue<O>(j);
	  dominator<O>()[j] = d;
	  best_move<O>()[j] = const_cast<NtesukiMove*>(d->getBestMove<O>(j));
	}
	else
	{
	  values<O>   ()[j] = ProofDisproof::AttackBack();
	  dominator<O>()[j] = NULL;
	  NtesukiMove& move_ab = moves<O>().addAttackBack(this);
	  move_ab.setCheckmateFail<O>(j);
	  best_move<O>()[j] = &move_ab;
	}
      }
    }
  }
  else
  {
    values<P>()[i] = r;
    best_move<P>()[i] = m;
    dominator<P>()[i] = d;
  }

#ifndef NDEBUG
  if (by_simulation)
  {
    ntesuki_assert(r.isFinal());
  }

  if (m)
  {
    ntesuki_assert(r.isFinal());
    ntesuki_assert(m->getRecord() || d);
    if (m->isAttackBack())
    {
      ntesuki_assert(r == ProofDisproof::AttackBack());
    }
  }

  if (key.turn() == P)//attaker's turn
  {
    if (values<P>()[i].isCheckmateSuccess())
    {
      ntesuki_assert(m);
    }
  }
  else//defender's turn
  {
    if (values<P>()[i].isCheckmateFail())
    {
      ntesuki_assert(m);
    }
  }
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
	if (it->getValue<WHITE>(pass_left).isCheckmateSuccess() &&
	    !it->getDominator<WHITE>(pass_left))
	{
	  setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			   it->getBestMove<WHITE>(pass_left), &(*it), false);
	  return;
	}
	if (it->getValue<BLACK>(pass_left).isCheckmateFail() &&
	    !it->getDominator<BLACK>(pass_left))
	{
	  setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			   it->getBestMove<BLACK>(pass_left), &(*it), false);
	  break;
	}
      }
      else if (isBetterFor<BLACK>(&(*it)))
      {
	if (it->getValue<BLACK>(pass_left).isCheckmateSuccess() &&
	    !it->getDominator<BLACK>(pass_left))
	{
	  setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			   it->getBestMove<BLACK>(pass_left), &(*it), false);
	  return;
	}
	else if (it->getValue<WHITE>(pass_left).isCheckmateFail() &&
		 !it->getDominator<WHITE>(pass_left))
	{
	  setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			   it->getBestMove<WHITE>(pass_left), &(*it), false);
	  break;
	}
      }
    }
  }
}

template <osl::Player P>
void
osl::ntesuki::PdNtesukiRecord::
propagate_same_board_list(int pass_left)
{
  for (RecordList::iterator it = same_board_list->begin();
       it != same_board_list->end(); it++)
  {
    if (it->isBetterFor<P>(this))
    {
      if (!it->getValue<P>(pass_left).isFinal())
      {
	setResult<P>(pass_left, getValue<P>(pass_left),
		     getBestMove<P>(pass_left), this, false);
	return;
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
    //moves<P>().front().setCheckmateSuccess<O>();
    std::fill(best_move<P>().begin(), best_move<P>().end(), &moves<P>().front());

    const Player O = PlayerTraits<P>::opponent;
    std::fill(values<P>().begin(), values<P>().end(), ProofDisproof::Checkmate());
    std::fill(values<O>().begin(), values<O>().end(), ProofDisproof::AttackBack());

    NtesukiMove& move_ab = moves<O>().addAttackBack(this);
    //move_ab.setCheckmateFail<O>();
    std::fill(best_move<O>().begin(), best_move<O>().end(), &move_ab);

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
    attack_back.setRecord(this);
    attack_back.setHEstimates(1, 1);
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
    setResult<BLACK>(int i,
		     const PdNtesukiResult& r,
		     NtesukiMove *m,
		     const PdNtesukiRecord* d,
		     bool bs);
    template
    void PdNtesukiRecord::
    setResult<WHITE>(int i,
		     const PdNtesukiResult& r,
		     NtesukiMove *m,
		     const PdNtesukiRecord* d,
		     bool bs);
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
	 << "visited:\t"  << record.isVisited() << "\n"
	 << record.key << "\n";
      
      os << "\tMOVE_B\tVALUE_B\tD_B\tMOVE_W\tVALUE_W\tD_W\n";
      for(size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
      {
	os << i << "\tmove("
	   << record.getBestMove<BLACK>(i) << ")\t"
	   << record.getValue<BLACK>(i) << "\t"
	   << record.getDominator<BLACK>(i) << "\tmove("
	   << record.getBestMove<WHITE>(i) << ")\t"
	   << record.getValue<WHITE>(i) << "\t"
	   << record.getDominator<WHITE>(i) << "\n";
      }
      return os;
    }
  }
}
