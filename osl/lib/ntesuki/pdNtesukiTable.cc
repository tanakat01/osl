/* ntesukiTable.cc
 */
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include <iostream>

osl::ntesuki::PdNtesukiTable::
PdNtesukiTable(unsigned int capacity, bool verbose)
  : table(new Table(capacity)), verbose(verbose) {}

osl::ntesuki::PdNtesukiTable::
~PdNtesukiTable()
{
  if (verbose)
  {
    std::cerr << "~NtesukiTable size " << size()
	      << ", cache hit " << table->numCacheHit
	      << ", table full " << table->numRecordAfterFull << "\n";
  }
}

bool osl::ntesuki::PdNtesukiTable::
isVerbose() const
{
  return verbose;
}

void osl::ntesuki::PdNtesukiTable::
loopSetPath(PathEncoding const& path, int passLeft)
{
  loopPathSet[passLeft].insert(path);
}

bool osl::ntesuki::PdNtesukiTable::
loopFindPath(PathEncoding const& path, int passLeft) const
{
  PathSet::const_iterator phit = loopPathSet[passLeft].find(path);
  return (phit != loopPathSet[passLeft].end());
}

using namespace osl;
using namespace osl::ntesuki;
using namespace osl::hash;

static void
dump_error(const HashKey& key,
	   const PdNtesukiRecord* record,
	   const HashKey& key_child,
	   const PdNtesukiRecord* record_child,
	   const NtesukiMove& m,
	   int pass_left)
{
  if (!record_child)
  {
    std::cerr << "lost child while looking at all moves\n"
	      << "pass left: " << pass_left << "\n"
	      << *record
	      << key.getSignature()
	      << "\n --" << m << "-->\n"
	      << key_child.getSignature() << "\n";
  }
  else
  {
    std::cerr << "the value of child not reflected to parent\n"
	      << pass_left << "\n"
	      << key.getSignature()
	      << "\n --" << m << "-->\n"
	      << key_child.getSignature() << "\n";
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      std::cerr << i << "\t"
		<< BLACK << record->getValue<BLACK>(i)
		<< "->"
		<< record_child->getValue<BLACK>(i)
		<< "\t "
		<< WHITE << record->getValue<WHITE>(i)
		<< "->"
		<< record_child->getValue<WHITE>(i) << "\n";
	}
  }
}

template <Player P>
static bool
checkAttackProof(const osl::ntesuki::PdNtesukiTable* table,
		 const osl::NumEffectState& state,
		 const osl::hash::HashKey& key,
		 const osl::ntesuki::PdNtesukiRecord *record,
		 int pass_left)
{
  const Player attacker = P;
  if (record->getDominator<attacker>(pass_left))
  {
    //set by dominance
    return true;
  }

  const NtesukiMove *m = record->getBestMove<attacker>(pass_left);

  if (m == NULL)
  {
    std::cerr << "best move is not set\n"
	      << key.getSignature()
	      << "\n";
    return false;
  }
  if (m->isImmediateCheckmate()) return true;

  const HashKey key_child = key.newHashWithMove(m->getMove());
  const PdNtesukiRecord* record_child = table->find(key_child);
  if (!record->getDominator<attacker>(pass_left) &&
      (!record_child || 
       !(record_child->getValue<attacker>(pass_left).isCheckmateSuccess())))
  {
    dump_error(key, record, key_child, record_child, *m, pass_left);
    return false;
  }
  return true;
}

template <Player P>
static bool
checkAttackDisproof(const PdNtesukiTable* table,
		    const NumEffectState& state,
		    const HashKey& key,
		    const PdNtesukiRecord *record,
		    int pass_left)
{
  const Player attacker = P;
  if (record->getDominator<attacker>(pass_left))
  {
    //set by dominance
    return true;
  }
  
  if (record->getValue<attacker>(pass_left) == ProofDisproof::LoopDetection())
    return true;//TODO twin list
  else if (record->getValue<attacker>(pass_left) == ProofDisproof::AttackBack())
    return true;
  
  const NtesukiMoveList moves = record->moves<P>();
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
    if (osl::move_classifier::PlayerMoveAdaptor<osl::move_classifier::Check>::
	isMember(state, m.getMove()) ^ m.isCheck())
    {
      std::cerr << "corrupt move\n" << state << record->moves<P>() << "\n";
      return false;
    }

    if ((0 == pass_left) && !m.isCheck())
    {
      continue;
    }
    
    const HashKey key_child = key.newHashWithMove(m.getMove());
    const PdNtesukiRecord* record_child = table->find(key_child);
    
    if (m.isPawnDropCheckmate())
    {
      if (record_child->getValueSlow(attacker, pass_left) !=  ProofDisproof::NoEscape())
      {
	std::cerr << "found invalid pawn drop checkmate move\n"
		  << state << m << "\n";
	return false;
      }
      continue;
    }

    if (record->getDominator<attacker>(pass_left))
    {
      continue;
    }
    else if(!record_child)
    {
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
#if 0
    else if (record_child->isNtesuki<attacker>(pass_left))
    {
      continue;
    }
    else if (!record_child->getValue<attacker>(pass_left).isCheckmateFail())
    {
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
#endif
  }
  return true;
}

template <Player P>
static bool
checkDefenseProof(const osl::ntesuki::PdNtesukiTable* table,
		 const osl::NumEffectState& state,
		 const osl::hash::HashKey& key,
		 const osl::ntesuki::PdNtesukiRecord *record,
		 int pass_left)
{
  const Player attacker = P;
  const Position defense_king_position
    = state.getKingPosition(state.getTurn());
  const bool under_attack
    = state.hasEffectBy(alt(state.getTurn()), defense_king_position);

  if (record->getDominator<attacker>(pass_left))
  {
    //set by dominance
    return true;
  }
  bool pass_checked = false;
  bool ab_checked = false;

  const NtesukiMoveList moves = record->moves<P>();
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
    if (m.isAttackBack())
    {
      //TODO check attack back
      ab_checked = true;
    }
    else if (m.isPass())
    {
      const HashKey key_child = key.newHashWithMove(m.getMove());
      const PdNtesukiRecord* record_child = table->find(key_child);
      if (!record->getDominator<attacker>(pass_left) &&
	  (!record_child || 
	   !(record_child->getValue<attacker>(pass_left - 1).isCheckmateSuccess())))
      {
	dump_error(key, record, key_child, record_child, m, pass_left);
	return false;
      }
      pass_checked = true;
    }
    else
    {
      const HashKey key_child = key.newHashWithMove(m.getMove());
      const PdNtesukiRecord* record_child = table->find(key_child);
      if (!record->getDominator<attacker>(pass_left) &&
	  (!record_child || 
	   !record_child->getValue<attacker>(pass_left).isCheckmateSuccess()))
      {
	dump_error(key, record, key_child, record_child, m, pass_left);
	return false;
      }
    }
  }
  if (0 != pass_left &&
      !under_attack)
  {
    if (!pass_checked || !ab_checked)
    {
      std::cerr << "pass checked\t" << pass_checked << "\n"
		<< "inversion checked\t" << ab_checked << "\n"
		<< *record;
      return false;
    }
  }
  return true;
}

template <Player P>
static bool
checkDefenseDisproof(const osl::ntesuki::PdNtesukiTable* table,
		     const osl::NumEffectState& state,
		     const osl::hash::HashKey& key,
		     const osl::ntesuki::PdNtesukiRecord *record,
		     int pass_left)
{
  const Player attacker = P;
  //  const Player defender = PlayerTraits<P>::opponent;
  if (record->getDominator<attacker>(pass_left))
  {
    //set by dominance
    return true;
  }

  /* TODO attack back : want to make some simple checks
   *  - NtesukiMove is consistent with the state i.e. record->getBestMove(pass_left).isAttackBack();
   *  - The attack back holds:
   *     i.e. table<opponent>.find(key).getValue<attacker>(pass_left - 1).isCheckmateSuccess()
   */
#if 0
  if (record->getValue<attacker>(pass_left) == ProofDisproof::AttackBack())
  {
    if (record->getBestMove<attacker>(pass_left)->isAttackBack())
    {
      std::cerr << "value is attack back, although best move is not\n"
		<< *record;
      return false;
    }
    if (pass_left > 0 &&
	!record->getValue<defender>(pass_left - 1).isCheckmateSuccess())
    {
      std::cerr << "value is attack back, although attack back is not proved\n"
		<< *record;
      return false;
    }
    return true;
  }
#endif

  //TODO loop
  if (record->getValue<attacker>(pass_left) == ProofDisproof::LoopDetection())
    return true;

  const NtesukiMove *m  = record->getBestMove<attacker>(pass_left);
  if (m == NULL)
  {
    std::cerr << "no best move set?\nattacker:"
	      << attacker << "\n"
	      << *record << "\n"
	      << pass_left << "\n"
	      << key.getSignature()
	      << "\n --" << m << "-->\n";
    return false;
  }

  if (m->isAttackBack())
  {
    if (record->getValue<attacker>(pass_left) == ProofDisproof::AttackBack())
    {
      return true;
    }

    std::cerr << "best move is attack back, but result is not?\nattacker:"
	      << attacker << "\n pass_left"
	      << pass_left << "\n"
	      << *record << "\n"
	      << key.getSignature() << "\n";
    return false;
  }

  const HashKey key_child = key.newHashWithMove(m->getMove());
  const PdNtesukiRecord* record_child = table->find(key_child);

  int pass_left_child = pass_left;
  if (m->isPass())
  {
    --pass_left_child;
    ntesuki_assert(pass_left_child >= 0);
  }
  else
  {
    ntesuki_assert(m->isValid());
  }

  if (!record->getDominator<attacker>(pass_left) &&
      (!record_child || 
       !record_child->getValue<attacker>(pass_left_child).isCheckmateFail()))
  {
    dump_error(key, record, key_child, record_child, *m, pass_left);
    return false;
  }
  return true;
}

template <Player P>
bool osl::ntesuki::PdNtesukiTable::
isConsistent(const PdNtesukiRecord* record,
	     const NumEffectState& state) const
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  ntesuki_assert(record);
  const HashKey key = record->key;

  const NtesukiMoveList& moves = record->moves<P>();
  /* Check if each moves are sane
   *  - if a move has record, it should be the record after the move
   *  - if a move is success(fail), and is from an attacker's(defender) position,
   *    the position should be a success(fail).
   */
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
    // if a move has record, it should be the record after the move
    if (m.getRecord() && !m.isAttackBack())
    {
      HashKey key_child = key.newHashWithMove(m.getMove());
      const PdNtesukiRecord* record_child = find(key_child);

      if (m.getRecord() != record_child)
      {
	std::cerr << "record in ntesuki move does not match the real next move\n"
		  << key.getSignature()
		  << "\n --" << m << "-->\n"
		  << key_child.getSignature() << "\n"
		  << m.getRecord()
		  << " != "
		  << record_child
		  << "\n";
	return false;
      }
    }// sane record

    //  if a move is success(fail), and is from an attacker's(defender) position,
    //  the position should be a success(fail).
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (m.isCheckmateSuccess<attacker>(i) &&
	  key.isPlayerOfTurn(attacker) &&
	  !(record->getValue<attacker>(i).isCheckmateSuccess()))
      {
	std::cerr << *record << "\n"
		  << m << " is a win move, but node is not CheckmateSuccess.\n";
	return false;
      }
      else if (m.isCheckmateFail<defender>(i) &&
	       key.isPlayerOfTurn(defender) &&
	       !(record->getValue<defender>(i).isCheckmateFail()))
      {
	std::cerr << *record
		  << m << " is a lose move, but node is not NoCheckmateFail.\n";
	return false;
      }
    }// move and parent record
  }// move sanity

#if 1
  /* See if values are set symmetrically for players
   */
  for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
  {
    if (record->getValue<attacker>(i).isCheckmateSuccess())
    {
      if (!record->getValue<defender>(i).isCheckmateFail())
      {
	std::cerr << "checkmate set for attacker, but opponent value not set\n" << *record;
	return false;
      }
    }
    if (record->getValue<defender>(i).isCheckmateSuccess())
    {
      if (!record->getValue<attacker>(i).isCheckmateFail())
      {
	std::cerr << "checkmate set for defender, but opponent value not set\n" << *record;
	return false;
      }
    }
  }
#endif
  /* Check if best_move is sane
   *  - best move should have a record, which should be the record after the move
   *  - if the best move is set for the player in turn, the position should be a
   *    win for the player, and if set for the opponent, a lose for the player
   */
  for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
  {
    const Player player = state.getTurn();
    if (record->getBestMoveSlow(player, i))
    {
      const NtesukiMove *best_move = record->getBestMoveSlow(player, i);
      if(best_move->isImmediateCheckmate())
      {
      }
      else if (best_move->isAttackBack())
      {
	const PdNtesukiRecord* dominance = record->getDominatorSlow(player, i);
	const NtesukiMove *best_move_with_dominance = NULL;
	while (dominance)
	{
	  best_move_with_dominance = dominance->getBestMoveSlow(player, i);
	  dominance = dominance->getDominatorSlow(player, i);	
	}
	const PdNtesukiRecord* record_child = best_move_with_dominance ?
	  best_move_with_dominance->getRecord() : record;

	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "in turn to move\n"
		    << "best move is attack back, but record is not properly set\n"
		    << *record
		    << best_move->getRecord() << "\n"
		    << record_child << "\n"
		    << record << "\n";
	  return false;
	}
      }
      else
      {
	HashKey key_child = key.newHashWithMove(best_move->getMove());
	const PdNtesukiRecord* dominance = record->getDominatorSlow(player, i);
	const PdNtesukiRecord* record_child = dominance ?
	  dominance->getBestMoveSlow(player, i)->getRecord() :
	  find(key_child);
	
	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "best move not set propery\n"
		    << "dominance:" << dominance << "\n"
		    << *record
		    << key.getSignature()
		    << "\n --" << *best_move << "-->\n"
		    << key_child.getSignature() << "\n"
		    << best_move->getRecord()
		    << " != "
		    << record_child
		    << "\n";
	  return false;
	}
      
	if (!(record->getValueSlow(player, i).isCheckmateSuccess()))
	{
	  std::cerr << "best move set for " << player << " and not a checkmate\n"
		    << key.getSignature() << "\n"
		    << "pass_left\t" << i
		    << "\n" << *record;
	  return false;
	}
      }
    }

    const Player opponent = alt(player);
    if (record->getBestMoveSlow(opponent, i))
    {
      const NtesukiMove *best_move = record->getBestMoveSlow(opponent, i);
      if(best_move->isImmediateCheckmate())
      {
      }
      else if (best_move->isAttackBack())
      {
	const PdNtesukiRecord* dominance = record->getDominatorSlow(opponent, i);
	const NtesukiMove *best_move_with_dominance = NULL;
	while (dominance)
	{
	  best_move_with_dominance = dominance->getBestMoveSlow(opponent, i);
	  dominance = dominance->getDominatorSlow(opponent, i);
	}
	const PdNtesukiRecord* record_child = best_move_with_dominance ?
	  best_move_with_dominance->getRecord() : record;

	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "in opponent turn to move\n"
		    << "best move is attack back, but record is not properly set\n"
		    << *record
		    << best_move->getRecord() << "\n"
		    << record_child << "\n"
		    << record << "\n";
	  return false;
	}
      }
      else//best_move is normal
      {
	HashKey key_child = key.newHashWithMove(best_move->getMove());
	const PdNtesukiRecord* dominance = record->getDominatorSlow(opponent, i);
	const PdNtesukiRecord* record_child = dominance ?
	  dominance->getBestMoveSlow(opponent, i)->getRecord() :
	  find(key_child);

	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "best move not set propery\n"
		    << "dominance:" << dominance << "\n"
		    << *record
		    << key.getSignature()
		    << "\n --" << *best_move << "-->\n"
		    << key_child.getSignature() << "\n"
		    << best_move->getRecord()
		    << " != "
		    << record_child
		    << "\n";
	  return false;
	}
      }

      if (!(record->getValueSlow(opponent, i).isCheckmateFail()))
      {
	std::cerr << "best move set and not a checkmate\n"
		  << key.getSignature() << "\n"
		  << "pass_left\t" << i
		  << "\n" << *record;
	return false;
      }
    }
  }
  
  /* futher checks depending on values
   */
  if (key.isPlayerOfTurn(attacker))
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getValue<attacker>(i).isCheckmateSuccess()))
      {
	//might have been proven by a less ntesuki
	return checkAttackProof<attacker>(this, state, key, record, i);
      }
      else if ((record->getValue<attacker>(i).isCheckmateFail()) &&
	       !checkAttackDisproof<attacker>(this, state, key, record, i))
      {
	return false;
      }
    }
  }
  else//defender
  {
    const Position defense_king_position
      = state.getKingPosition(state.getTurn());
    const bool under_attack
      = state.hasEffectBy(alt(state.getTurn()), defense_king_position);

    bool is_fail = true;
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (!under_attack && 0 == i) continue;
#if 0
      if (record->getValue<attacker>(i).isCheckmateFail())
      {
	if (!is_fail)
	{
	  std::cerr << "\nntesuki fail set for " << i
		    << " although results for less pass_lefts not disproved\n"
		    << *record;
	  return false;
	}
      }
#endif
      else
      {
	is_fail = false;
      }
    }
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getValue<attacker>(i).isCheckmateSuccess()))
      {
	return checkDefenseProof<attacker>(this, state, key, record, i);
      }
      else if ((record->getValue<attacker>(i).isCheckmateFail()) &&
	       !checkDefenseDisproof<attacker>(this, state, key, record, i))
      {
	return false;
      }
    }
  }
  return true;
}

namespace osl
{
  namespace ntesuki
  {
    template bool osl::ntesuki::PdNtesukiTable::isConsistent<BLACK>(const PdNtesukiRecord*, const NumEffectState&) const;
    template bool osl::ntesuki::PdNtesukiTable::isConsistent<WHITE>(const PdNtesukiRecord*, const NumEffectState&) const;
  }
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
