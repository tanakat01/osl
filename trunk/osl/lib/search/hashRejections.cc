/* hashRejections.cc
 */
#include "osl/search/hashRejections.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"
#include "osl/stl/hash_map.h"

struct osl::search::HashRejections::Table
{
  struct Entry
  {
    PieceStand black_stand;    
  };
  typedef hash_map<hash::SignatureKey, Entry> table_t;
  table_t table;
};

struct osl::search::HashRejections::RootTable
{
  struct Entry
  {
    PieceStand black_stand;
    HashKey parent;
  };
  typedef hash_map<hash::SignatureKey, Entry> table_t;
  table_t table;
};

osl::search::HashRejections::
HashRejections() : root_table(new RootTable), table(new Table)
{
}
osl::search::HashRejections::
HashRejections(const HashRejections& src) : root_table(src.root_table), table(new Table(*src.table))
{
}
osl::search::
HashRejections::~HashRejections()
{
}
osl::search::HashRejections::
HashRejections& osl::search::HashRejections::
operator=(const HashRejections& src)
{
  if (this != &src) {
    root_table = src.root_table;
    table.reset();
    table.reset(new Table(*src.table));
  }
  return *this;
}

void osl::search::
HashRejections::addRejectionRoot(const NumEffectState& parent, const HashKey& key, Move move)
{
  MoveVector moves;
  LegalMoves::generate(parent, moves);

  assert(HashKey::calcHash(parent) == key);
  for (size_t i=0; i<moves.size(); ++i) {
    if (moves[i] == move)
      continue;
    const HashKey new_key = key.newHashWithMove(moves[i]);
    RootTable::Entry& e = root_table->table[new_key.getSignatureKey()];
    e.parent = key;
    e.black_stand = new_key.blackStand();
  }
}

void osl::search::
HashRejections::clearRejectionRoot(const NumEffectState& parent, const HashKey& key, Move move)
{
  MoveVector moves;
  LegalMoves::generate(parent, moves);

  for (size_t i=0; i<moves.size(); ++i) {
    if (moves[i] == move)
      continue;
    const HashKey new_key = key.newHashWithMove(moves[i]);
    root_table->table.erase(new_key.getSignatureKey());
  }
}

void osl::search::
HashRejections::addRejection(const NumEffectState& parent, const HashKey& key, Move move)
{
  MoveVector moves;
  LegalMoves::generate(parent, moves);

  for (size_t i=0; i<moves.size(); ++i) {
    if (moves[i] == move)
      continue;
    const HashKey new_key = key.newHashWithMove(moves[i]);
    Table::Entry& e = table->table[new_key.getSignatureKey()];
    e.black_stand = new_key.blackStand();
  }
}

void osl::search::
HashRejections::clearRejection(const NumEffectState& parent, const HashKey& key, Move move)
{
  MoveVector moves;
  LegalMoves::generate(parent, moves);

  for (size_t i=0; i<moves.size(); ++i) {
    if (moves[i] == move)
      continue;
    const HashKey new_key = key.newHashWithMove(moves[i]);
    table->table.erase(new_key.getSignatureKey());
  }
}

bool osl::search::
HashRejections::rejectionProbe(const HashKey& cur, const HashKey& parent) const
{
  {
    RootTable::table_t::const_iterator p = root_table->table.find(cur.getSignatureKey());
    if (p != root_table->table.end() && p->second.parent != parent) {
      if (cur.turn() == BLACK) 
      {
	if (cur.blackStand().isSuperiorOrEqualTo(p->second.black_stand))
	  return true;
      }
      else 
      {
	if (p->second.black_stand.isSuperiorOrEqualTo(cur.blackStand()))
	  return true;
      }
    }
  }
  {
    Table::table_t::const_iterator p = table->table.find(cur.getSignatureKey());
    if (p != table->table.end()) {
      if (cur.turn() == BLACK) 
      {
	if (cur.blackStand().isSuperiorOrEqualTo(p->second.black_stand))
	  return true;
      }
      else 
      {
	if (p->second.black_stand.isSuperiorOrEqualTo(cur.blackStand()))
	  return true;
      }
    }
  }
  return false;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
