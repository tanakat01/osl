/* ntesukiTable.cc
 */
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/ntesuki/enhancements.h"
#include "osl/effect_util/effectUtil.h"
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
	      << *record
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
    std::cerr << "checkAttackProof : record_child\n";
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
  else if (record->isByFixed<attacker>())
    return true;
  
  const NtesukiMoveList moves = record->moves;
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
    if (m.isPass() || !m.isAttack()) continue;
    if ((osl::move_classifier::PlayerMoveAdaptor<osl::move_classifier::Check>::
	isMember(state, m.getMove()) ^ m.isCheck()))
    {
      std::cerr << "corrupt move\n" << state << record->moves << "\n";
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
      if ((record_child->getValueSlow(attacker, 0) !=
	   ProofDisproof::NoEscape() &&
	   record_child->getValueSlow(attacker, 0) !=
	   ProofDisproof::PawnCheckmate())
	  &&
	  (record_child->getValueSlow(attacker, 1) !=
	   ProofDisproof::NoEscape() &&
	   record_child->getValueSlow(attacker, 1) !=
	   ProofDisproof::PawnCheckmate()))
      {
	std::cerr << "found invalid pawn drop checkmate move\n"
		  << state << m << "\n"
		  << *record_child << "\n";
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
      if (m.isNoPromote()) continue;
      std::cerr << "checkAttackDisproof : record_child\n";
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
  if (!under_attack)
  {
    const PdNtesukiRecord *record_pass = record->getPass();
    if (!record_pass)
    {
      std::cerr << "checkDefenseProof : no record after pass\n";
      return false;
    }
    PdNtesukiResult pass_result = record_pass->getValue<attacker>(pass_left - 1);
    if (!pass_result.isCheckmateSuccess())
    {
      std::cerr << "checkDefenseProof : record after pass is not success\n";
      return false;
    }
  }

  if (record->getDominator<attacker>(pass_left))
  {
    //set by dominance
    return true;
  }

  const NtesukiMoveList moves = record->moves;
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
#ifdef NO_CHECK_DEFENSE
    if (move_it->isCheck()) continue;
#endif
    const HashKey key_child = key.newHashWithMove(m.getMove());
    const PdNtesukiRecord* record_child = table->find(key_child);
    if (!record->getDominator<attacker>(pass_left) &&
	(!record_child || 
	 !record_child->getValue<attacker>(pass_left).isCheckmateSuccess()))
    {
      std::cerr << "checkDefenseProof : NORMAL record_child\n";
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
  }
  
  if (0 != pass_left &&
      !under_attack)
  {
    if (record->getPass() == NULL ||
	!record->getPass()->template getValue<attacker>(pass_left - 1).isCheckmateSuccess())
    {
      std::cerr << "pass not checked\n"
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
  const Player defender = PlayerTraits<P>::opponent;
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

  /* ok if no check and pass_left == 0
   */
  const bool under_attack = EffectUtil::isKingInCheck(defender, state);
  if (!under_attack && (pass_left == 0))
  {
    return true;
  }
  
  //TODO loop
  if (record->getValue<attacker>(pass_left) == ProofDisproof::LoopDetection())
    return true;
  else if (record->isByFixed<attacker>())
    return true;

  const NtesukiMove *m  = record->getBestMove<attacker>(pass_left);

  /* either pass or bug
   */
  if (NULL == m)
  {
    if (NULL == record->getPass())
    {
      std::cerr << "no best move set?\nattacker:"
		<< attacker << "\npass_left: "
		<< pass_left << "\n"
		<< *record
		<< "no move after pass recorded\n";
      return false;
    }
    else if (pass_left > 0 &&
	     !record->getPass()->template getValue<attacker>(pass_left - 1).isCheckmateFail())
    {
      std::cerr << "no best move set?\nattacker:"
		<< attacker << "\npass_left: "
		<< pass_left << "\n"
		<< *record
		<< "record after pass:\n"
		<< *record->getPass();
      return false;
    }
    return true;
  }//pass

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

  if (m->isImmediateCheckmate()) return true;
  if (!record->getDominator<attacker>(pass_left) &&
      (!record_child || 
       !record_child->getValue<attacker>(pass_left_child).isCheckmateFail()))
  {
    std::cerr << "checkDefenseDisproof : record_child\n";
    dump_error(key, record, key_child, record_child, *m, pass_left);
    return false;
  }
  return true;
}

template <Player attacker>
bool osl::ntesuki::PdNtesukiTable::
isConsistent(const PdNtesukiRecord* record,
	     const NumEffectState& state) const
{
  const Player defender = PlayerTraits<attacker>::opponent;
  ntesuki_assert(record);
  const HashKey key = record->key;

#ifdef GHI_WORKAROUND
  for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
  {
    if (record->getValue<attacker>(i) == ProofDisproof::LoopDetection())
    {
      std::cerr << "the value is LoopDetection\n";
      return false;
    }
  }
#endif

  const NtesukiMoveList& moves = record->moves;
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
    if (m.getRecord())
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
		  << "attacker: " << attacker << "\n"
		  << m << " is a win move, but node is not CheckmateSuccess.\n";
	return false;
      }
      else if (m.isCheckmateFail<attacker>(i) &&
	       key.isPlayerOfTurn(defender) &&
	       !(record->getValue<attacker>(i).isCheckmateFail()))
      {
	std::cerr << *record
		  << "attacker: " << attacker << "\n"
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
  /* see if dominatior is set properly
   */
  Player player = BLACK;
  for (int pcount = 0; pcount < 2; pcount++)
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      const PdNtesukiRecord* dominator = record->getDominatorSlow(player, i);
      if (dominator)
      {
	if (record->getValueSlow(player, i) !=
	    dominator->getValueSlow(player, i))
	{
	  std::cerr << "result differ from dominator\n"
		    << player << "\t" << i << "\n"
		    << *record
		    << *dominator;
	  return false;
	}
      }
    }
    player = alt(player);
  }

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
      else
      {
	HashKey key_child = key.newHashWithMove(best_move->getMove());
	const PdNtesukiRecord* dominance = record->getDominatorSlow(player, i);
	const PdNtesukiRecord* record_child = dominance ?
	  dominance->getBestMoveSlow(player, i)->getRecord() :
	  find(key_child);
	
	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "best move not set propery for player\n"
		    << player << "\t" << i << "\n"
		    << "dominance:" << dominance << "\n"
		    << *record
		    << key.getSignature()
		    << "\n --" << *best_move << "-->\n"
		    << key_child.getSignature() << "\n"
		    << best_move->getRecord()
		    << " != "
		    << record_child
		    << "\n";
	  if (dominance)
	    std::cerr << *dominance;
	  return false;
	}
	if (!(record->getValueSlow(player, i).isCheckmateSuccess()))
	{
	  std::cerr << "best move set for " << player << " and not a checkmate\n"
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
      else//best_move is normal
      {
	HashKey key_child = key.newHashWithMove(best_move->getMove());
	const PdNtesukiRecord* dominance = record->getDominatorSlow(opponent, i);
	const PdNtesukiRecord* record_child = dominance ?
	  dominance->getBestMoveSlow(opponent, i)->getRecord() :
	  find(key_child);

	if (best_move->getRecord() != record_child)
	{
	  std::cerr << "best move not set propery for opponent\n"
		    << opponent << "\t" << i << "\n"
		    << "dominance:" << dominance << "\n"
		    << *record
		    << key.getSignature()
		    << "\n --" << *best_move << "-->\n"
		    << key_child.getSignature() << "\n"
		    << best_move->getRecord()
		    << " != "
		    << record_child
		    << "\n";
	  if (dominance)
	    std::cerr << *dominance;
	  return false;
	}
      }

#ifndef GHI_WORKAROUND
      if (!(record->getValueSlow(opponent, i).isCheckmateFail()))
      {
	std::cerr << "best move set and not a checkmate\n"
		  << key.getSignature() << "\n"
		  << "pass_left\t" << i
		  << "\n" << *record;
	return false;
      }
#endif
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
