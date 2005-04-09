/* ntesukiTable.cc
 */
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include <iostream>

osl::ntesuki::PdNtesukiTable::
PdNtesukiTable(unsigned int capacity, Player attacker, bool verbose)
  : table(new Table(capacity)), verbose(verbose), attacker(attacker) {}

osl::ntesuki::PdNtesukiTable::
~PdNtesukiTable()
{
  if (verbose)
  {
    std::cerr << "NtesukiTable size: " << size() 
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

bool osl::ntesuki::PdNtesukiTable::
isConsistent() const
{
  for (Table::const_iterator it = begin();
       it != end(); ++it)
  {
    const HashKey key = it->first;
    const PdNtesukiRecord* record = &(it->second.front());
    const Move best_move = record->getBestMove();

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
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
