#include "osl/checkmate/analyzer/proofTreeDepth.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/stl/hash_map.h"
#include "osl/pointerHash.h"

struct osl::checkmate::analyzer::ProofTreeDepth::Table
  : public osl::hash_map<const CheckHashRecord*, unsigned int>
{
};

osl::checkmate::analyzer::
ProofTreeDepth::ProofTreeDepth()
  : table(new Table())
{
}

osl::checkmate::analyzer::
ProofTreeDepth::~ProofTreeDepth()
{
}

unsigned int osl::checkmate::analyzer::
ProofTreeDepth::depth(const CheckHashRecord *record, bool is_or_node) const
{
  assert(record);
  assert(isCheckmateSuccess(record->proofDisProof));
  return (is_or_node ? orNode(record) : andNode(record));
}

unsigned int osl::checkmate::analyzer::
ProofTreeDepth::orNode(const CheckHashRecord *record) const
{
  assert(record);
  assert(isCheckmateSuccess(record->proofDisProof));
  if (record->finalByDominance)
    return 0;
  const Table::const_iterator p = table->find(record);
  if (p != table->end())
    return p->second;

  const CheckMoveList& l = record->moves;
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if (! p->record)
      continue;
    if (! isCheckmateSuccess(p->record->proofDisProof))
      continue;
    const unsigned int depth = andNode(p->record) + 1;
    (*table)[record] = depth;
    return depth;
  }
  assert(l.empty());
  return 0;	// or node で指手がなくて詰 => 逃げてない
}

unsigned int osl::checkmate::analyzer::
ProofTreeDepth::andNode(const CheckHashRecord *record) const
{
  assert(record);
  assert(isCheckmateSuccess(record->proofDisProof));
  if (record->finalByDominance)
    return 0;
  const Table::const_iterator p = table->find(record);
  if (p != table->end())
    return p->second;
  unsigned int result = 0;	// and node で指手がなくて詰 => 逃げられない

  const CheckMoveList& l = record->moves;
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if (! p->record)
      continue;
    const unsigned int depth = orNode(p->record) + 1;
    result = std::max(depth, result);
  }
  
  (*table)[record] = result;
  return result;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
