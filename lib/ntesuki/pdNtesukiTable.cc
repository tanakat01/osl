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
#if 0
bool osl::ntesuki::PdNtesukiTable::
isConsistent() const
{
  for (Table::const_iterator it = begin();
       it != end(); ++it)
  {
    const HashKey key = it->first;
    const PdNtesukiRecord* record = &(it->second.front());
    const Move best_move = record->getBestMove(pass_left);

    if (!best_move.isInvalid())
    {
      const HashKey key_child = key.newHashWithMove(best_move);
      const PdNtesukiRecord* record_child = find(key_child, best_move.to());
      if (!record_child)
      {
	std::cerr << "lost child\n"
		  << key.getSignature()
		  << "\n --" << best_move << "-->\n"
		  << key_child.getSignature() << "\n";
	return false;
      }

      bool corrupt_state = false;
      if (key.isPlayerOfTurn(attacker))
      {
	bool has_win = false;
	for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
	{
	  if ((*record_child)[i].isCheckmateSuccess()) has_win = true;
	  if ((*record)[i].isCheckmateSuccess() && !has_win)
	  {
	    corrupt_state = true;
	    break;
	  }
	}
      }
      else
      {
	bool has_lose = false;
	size_t i = PdNtesukiRecord::SIZE;
	do
	{
	  --i;
	  int j = i;
	  if (best_move.isPass()) --j;
	  if (j == -1) continue;
	  
	  bool corrupt_state = false;
	  if ((*record_child)[j].isCheckmateFail()) has_lose = true;
	  if (((*record)[i] == ProofDisproof::NoCheckmate()) && !has_lose)
	  {
	    corrupt_state = true;
	    break;
	  }
	}
	while (i != 0);
      }
      if (corrupt_state)
      {
	std::cerr << "corrupt table\n"
		  << key.getSignature()
		  << "\n --" << best_move << "-->\n"
		  << key_child.getSignature() << "\n";
	for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
	{
	  std::cerr << i << "\t"
		    << (*record)[i]
		    << "\t "
		    << (*record_child)[i] << "\n";
	  
	}
	return false;
      }
    }
  }
  return true;
}
#endif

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
		<< record->getPdNtesukiResult(i)
		<< "\t "
		<< record_child->getPdNtesukiResult(i) << "\n";
    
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
  const NtesukiMove m = record->getBestMove(pass_left);
  const HashKey key_child = key.newHashWithMove(m.getMove());
  const PdNtesukiRecord* record_child = table->find(key_child, m.to());
  if (!record_child || 
      !(record_child->getPdNtesukiResult(pass_left).isCheckmateSuccess()))
  {
    dump_error(key, record, key_child, record_child, m, pass_left);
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
  if (record->getPdNtesukiResult(pass_left) == ProofDisproof::LoopDetection())
    return true;//TODO twin list
  else if (record->getPdNtesukiResult(pass_left) == ProofDisproof::AttackBack())
    return true;//TODO dual table
  
  if (!record->getPdNtesukiResult(pass_left).isCheckmateFail())
  {
    std::cerr << state << "\nnot a checkmate fail\n"
	      << record->getPdNtesukiResult(pass_left)
	      << "\n";
    return false;
  }

  for (size_t i = 0; i < record->moves.size(); ++i)
  {
    const NtesukiMove m = record->moves[i];
    if ((0 == pass_left) &&
	!osl::move_classifier::PlayerMoveAdaptor<osl::move_classifier::Check>::
	isMember(state, m.getMove()))
    {
      if (m.isCheck())
      {
	std::cerr << "corrupt move\n" << state << record->moves << "\n";
	return false;
      }
      continue;
    }

    const HashKey key_child = key.newHashWithMove(m.getMove());
    const PdNtesukiRecord* record_child = table->find(key_child, m.to());

    if (m.isPawnDropCheckmate())
    {
      if (record_child->getPdNtesukiResult(pass_left) !=  ProofDisproof::NoEscape())
      {
	std::cerr << "found invalid pawn drop checkmate move\n"
		  << state << m << "\n";
	return false;
      }

      continue;
    }

    if (!record_child || 
	!(record_child->getPdNtesukiResult(pass_left).isCheckmateFail()))
    {
      if (!m.isCheck()) continue;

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
  const Position defense_king_position
    = state.getKingPosition(state.getTurn());
  const bool under_attack
    = state.hasEffectBy(alt(state.getTurn()), defense_king_position);
  if (0 != pass_left && !under_attack)
  {
    const NtesukiMove m = NtesukiMove(Move::PASS(state.getTurn()));
    const HashKey key_child = key.newHashWithMove(m.getMove());
    const PdNtesukiRecord* record_child = table->find(key_child, Position::STAND());
    if (!record_child || 
	!(record_child->getPdNtesukiResult(pass_left - 1).isCheckmateSuccess()))
    {
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
  }
  //TODO check attack back
  for (size_t i = 0; i < record->moves.size(); ++i)
  {
    const NtesukiMove m = record->moves[i];
    const HashKey key_child = key.newHashWithMove(m.getMove());
    const PdNtesukiRecord* record_child = table->find(key_child, m.to());
    if (!record_child || 
	!(record_child->getPdNtesukiResult(pass_left).isCheckmateSuccess()))
    {
      dump_error(key, record, key_child, record_child, m, pass_left);
      return false;
    }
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
  //TODO attack back
  if (record->getPdNtesukiResult(pass_left) == ProofDisproof::AttackBack())
    return true;

  //TODO loop
  if (record->getPdNtesukiResult(pass_left) == ProofDisproof::LoopDetection())
    return true;


  const NtesukiMove m = record->getBestMove(pass_left);
  if (m.isInvalid())
  {
    std::cerr << "move invalid is best move?\n"
	      << pass_left << "\n"
	      << key.getSignature()
	      << "\n --" << m << "-->\n";
    return false;
  }

  const HashKey key_child = key.newHashWithMove(m.getMove());
  const PdNtesukiRecord* record_child = table->find(key_child, m.to());

  int pass_left_child = pass_left;
  if (m.isPass())
  {
    --pass_left_child;
    ntesuki_assert(pass_left_child >= 0);
  }
  else
  {
    ntesuki_assert(m.isValid());
  }

  if (!record_child || 
      !(record_child->getPdNtesukiResult(pass_left_child).isCheckmateFail()))
  {
    dump_error(key, record, key_child, record_child, m, pass_left);
    return false;
  }
  return true;
}


bool osl::ntesuki::PdNtesukiTable::
isConsistent(const HashKey& key, const NumEffectState& state) const
{
  const PdNtesukiRecord* record = find(key, Position::STAND());
  ntesuki_assert(record);

  if (key.isPlayerOfTurn(attacker))
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (record->getBestMove(i).isNormal()
	  && !(record->getPdNtesukiResult(i).isCheckmateSuccess())
	  )
      {
	std::cerr << "\nbest move set and not a checkmate\n"
		  << state << "pass_left\t" << i
		  << "\n" << record->getPdNtesukiResult(i) << "\n";
	return false;
      }
    }

    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getPdNtesukiResult(i).isCheckmateSuccess()))
      {
	//might have been proven by a less ntesuki
	return checkAttackProof(this, state, key, record, i);
      }
      else if ((record->getPdNtesukiResult(i).isCheckmateFail()) &&
	       !checkAttackDisproof(this, state, key, record, i))
      {
	return false;
      }
    }
  }
  else
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if (!record->getBestMove(i).isInvalid()
	  && !(record->getPdNtesukiResult(i).isCheckmateFail())
	  )
	return false;
    }
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      if ((record->getPdNtesukiResult(i).isCheckmateSuccess()) &&
	  !checkDefenseProof(this, state, key, record, i))
      {
	return false;
      }
      else if ((record->getPdNtesukiResult(i).isCheckmateFail()) &&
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
