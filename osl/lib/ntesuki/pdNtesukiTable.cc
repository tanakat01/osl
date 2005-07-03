/* ntesukiTable.cc
 */
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include <iostream>

osl::ntesuki::PdNtesukiTable::
PdNtesukiTable(unsigned int capacity, Player attacker, bool verbose)
  : table(new Table(capacity)), verbose(verbose), attacker(attacker) {}

osl::ntesuki::PdNtesukiTable::
~PdNtesukiTable()
{
  if (verbose)
  {
    std::cerr << "~NtesukiTable(" << attacker
	      << ") size " << size()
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
    std::cerr << "lost child\n"
	      << pass_left << "\n"
	      << key.getSignature()
	      << "\n --" << m << "-->\n"
	      << key_child.getSignature() << "\n";
  }
  else
  {
    std::cerr << "corrupt table\n"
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

static bool
checkAttackProof(const osl::ntesuki::PdNtesukiTable* table,
		 const osl::NumEffectState& state,
		 const osl::hash::HashKey& key,
		 const osl::ntesuki::PdNtesukiRecord *record,
		 int pass_left)
{
  const Player attacker = state.getTurn();
  const NtesukiMove *m = record->getBestMove(pass_left);
  if (m->isImmediateCheckmate()) return true;

  if (m == NULL)
  {
    std::cerr << state << "\nan invalid move is best move\n"
	      << m << "\n";
    return false;
  }
  const HashKey key_child = key.newHashWithMove(m->getMove());
  const PdNtesukiRecord* record_child = table->find(key_child);
  if (!record_child || 
      !(record_child->getValueSlow(attacker, pass_left).isCheckmateSuccess()))
  {
    dump_error(key, record, key_child, record_child, *m, pass_left);
    return false;
  }
  return true;
}

static bool
checkAttackDisproof(const PdNtesukiTable* table,
		    const NumEffectState& state,
		    const HashKey& key,
		    const PdNtesukiRecord *record,
		    int pass_left)
{
  const Player attacker = state.getTurn();
  if (record->getValueSlow(attacker, pass_left) == ProofDisproof::LoopDetection())
    return true;//TODO twin list
  else if (record->getValueSlow(attacker, pass_left) == ProofDisproof::AttackBack())
    return true;//TODO dual table
  
  if (!record->getValueSlow(attacker, pass_left).isCheckmateFail())
  {
    std::cerr << state << "\nnot a checkmate fail\n"
	      << record->getValueSlow(attacker, pass_left)
	      << "\n";
    return false;
  }

  const NtesukiMoveList moves = record->moves;
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
    if (osl::move_classifier::PlayerMoveAdaptor<osl::move_classifier::Check>::
	isMember(state, m.getMove()) ^ m.isCheck())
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
      if (record_child->getValueSlow(attacker, pass_left) !=  ProofDisproof::NoEscape())
      {
	std::cerr << "found invalid pawn drop checkmate move\n"
		  << state << m << "\n";
	return false;
      }

      continue;
    }

    if (!record_child || 
	!(record_child->getValueSlow(attacker, pass_left).isCheckmateFail()))
    {
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
  }
  return true;
}

static bool
checkDefenseProof(const osl::ntesuki::PdNtesukiTable* table,
		 const osl::NumEffectState& state,
		 const osl::hash::HashKey& key,
		 const osl::ntesuki::PdNtesukiRecord *record,
		 int pass_left)
{
  const Player attacker = alt(state.getTurn());
  const Position defense_king_position
    = state.getKingPosition(state.getTurn());
  const bool under_attack
    = state.hasEffectBy(alt(state.getTurn()), defense_king_position);

  bool pass_checked = false;
  bool ab_checked = false;

  const NtesukiMoveList moves = record->moves;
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
      if (!record_child || 
	  !(record_child->getValueSlow(attacker, pass_left - 1).isCheckmateSuccess()))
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
      if (!record_child || 
	  !(record_child->getValueSlow(attacker, pass_left).isCheckmateSuccess()))
      {
	dump_error(key, record, key_child, record_child, m, pass_left);
	return false;
      }
    }
  }
  if (0 != pass_left && !under_attack)
  {
    if (!pass_checked) std::cerr << "pass not checkd\n";
    if (!ab_checked) std::cerr << "attack back not checked\n";
    if (!pass_checked || !ab_checked) return false;
  }
  return true;
}

static bool
checkDefenseDisproof(const osl::ntesuki::PdNtesukiTable* table,
		     const osl::NumEffectState& state,
		     const osl::hash::HashKey& key,
		     const osl::ntesuki::PdNtesukiRecord *record,
		     int pass_left)
{
  const Player attacker = alt(state.getTurn());
  /* TODO attack back : want to make some simple checks
   *  - NtesukiMove is consistent with the state i.e. record->getBestMove(pass_left).isAttackBack();
   *  - The attack back holds:
   *     i.e. table<opponent>.find(key).getValueSlow(attacker, pass_left - 1).isCheckmateSuccess()
   */
  if (record->getValueSlow(attacker, pass_left) == ProofDisproof::AttackBack())
    return true;

  //TODO loop
  if (record->getValueSlow(attacker, pass_left) == ProofDisproof::LoopDetection())
    return true;


  const NtesukiMove *m  = record->getBestMove(pass_left);
  if (m == NULL)
  {
    std::cerr << "move invalid is best move?\n"
	      << record->getValueSlow(attacker, pass_left) << "\n"
	      << pass_left << "\n"
	      << key.getSignature()
	      << "\n --" << m << "-->\n";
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

  if (!record_child || 
      !(record_child->getValueSlow(attacker, pass_left_child).isCheckmateFail()))
  {
    dump_error(key, record, key_child, record_child, *m, pass_left);
    return false;
  }
  return true;
}


bool osl::ntesuki::PdNtesukiTable::
isConsistent(const HashKey& key, const NumEffectState& state) const
{
  const PdNtesukiRecord* record = find(key);
  ntesuki_assert(record);

  const NtesukiMoveList moves = record->moves;
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& m = *move_it;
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
    }
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (key.isPlayerOfTurn(attacker))
      {
	if (m.isCheckmateSuccess(i) &&
	    !(record->getValueSlow(attacker, i).isCheckmateSuccess()))
	{
	  std::cerr << *record << "\n"
		    << m << " is a win move, but node is not CheckmateSuccess.\n";
	  return false;
	}
      }
      else
      {
	if (m.isCheckmateFail(i) &&
	    !(record->getValueSlow(attacker, i).isCheckmateFail()))
	{
	  std::cerr << *record << "\n"
		    << m << " is a lose move, but node is not NoCheckmateFail.\n";
	  return false;
	}
      }
    }
  }

  if (key.isPlayerOfTurn(attacker))//attacker
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (record->getBestMove(i) &&
	  record->getBestMove(i)->isNormal())
      {
	if (!(record->getValueSlow(attacker, i).isCheckmateSuccess()))
	{
	  std::cerr << "\nbest move set and not a checkmate\n"
		    << state << "pass_left\t" << i
		    << "\n" << record->getValueSlow(attacker, i) << "\n";
	  return false;
	}
	if (!record->getBestMove(i)->getRecord() &&
	    !record->getBestMove(i)->isImmediateCheckmate())
	{
	  std::cerr << "\nbest move set but record not set\n"
		    << state << "pass_left\t" << i
		    << "\n" << record->getValueSlow(attacker, i) << "\n";
	  return false;
	}
      }
    }

    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getValueSlow(attacker, i).isCheckmateSuccess()))
      {
	//might have been proven by a less ntesuki
	return checkAttackProof(this, state, key, record, i);
      }
      else if ((record->getValueSlow(attacker, i).isCheckmateFail()) &&
	       !checkAttackDisproof(this, state, key, record, i))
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
      if (record->getValueSlow(attacker, i).isCheckmateFail())
      {
	if (!is_fail)
	{
	  std::cerr << "\nntesuki fail set for " << i
		    << " although results for less pass_lefts not disproved\n"
		    << state;

	  for (size_t j = 0; j < PdNtesukiRecord::SIZE; ++j)
	  {
	    std::cerr << j << "\t" << record->getValueSlow(attacker, j) << "\n";
	  }
	  return false;
	}
      }
      else
      {
	is_fail = false;
      }
    }
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (record->getBestMove(i) != NULL)
      {
	if(!(record->getValueSlow(attacker, i).isCheckmateFail()))
	{
	  std::cerr << "\nbest move set and not a checkmate-fail\n"
		    << state << "pass_left\t" << i
		    << "\n" << record->getValueSlow(attacker, i) << "\n";
	  return false;
	}
	if (!record->getBestMove(i)->getRecord())
	{
	  std::cerr << "\nbest move set but record not set\n"
		    << state << "pass_left\t" << i
		    << "\n" << record->getValueSlow(attacker, i) << "\n";
	  return false;
	}
      }
    }
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getValueSlow(attacker, i).isCheckmateSuccess()) &&
	  !checkDefenseProof(this, state, key, record, i))
      {
	return false;
      }
      else if ((record->getValueSlow(attacker, i).isCheckmateFail()) &&
	       !checkDefenseDisproof(this, state, key, record, i))
      {
	return false;
      }
    }
  }
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
