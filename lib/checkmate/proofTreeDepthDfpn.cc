/* proofTreeDepthDfpn.cc
 */
#include "osl/checkmate/proofTreeDepthDfpn.h"
#include "osl/checkmate/dfpn.h"
#include "osl/checkmate/dfpnRecord.h"
#include "osl/container/moveVector.h"
#include "osl/stl/hash_map.h"
#include "osl/apply_move/applyMove.h"

/**
 * 深さを記憶するテーブル.
 * -1 は探索中
 */
struct osl::checkmate::ProofTreeDepthDfpn::Table
  : public osl::hash_map<HashKey, int>
{
  NumEffectState state;
  const DfpnTable& table;
  Table(const DfpnTable& t) : table(t)
  {
  }
};

osl::checkmate::
ProofTreeDepthDfpn::ProofTreeDepthDfpn(const DfpnTable& dfpn_table)
  : table(new Table(dfpn_table))
{
}

osl::checkmate::
ProofTreeDepthDfpn::~ProofTreeDepthDfpn()
{
}

int osl::checkmate::
ProofTreeDepthDfpn::depth(const HashKey& key, const NumEffectState& state, bool is_or_node) const
{
  table->state = state;
  return (is_or_node ? orNode(key) : andNode(key));
}
int osl::checkmate::
ProofTreeDepthDfpn::orNode(const HashKey& key) const
{
  assert(key == HashKey(table->state));  
  const PieceStand white_stand = PieceStand(WHITE, table->state);
  DfpnRecord record = table->table.probe(key, white_stand);
  if (! record.proof_disproof.isCheckmateSuccess()) {
    // todo test immediate checkmate
    return 1;
  }
  const Table::const_iterator p = table->find(key);
  if (p != table->end())
    return p->second;
  (*table)[key] = -1;

  if (! record.best_move.isNormal())
  {
    // XXX // ImmediateCheckmate
    (*table)[key] = 1;
    return 1;
  }
  MoveVector moves;
  bool has_pawn_checkmate;
  if (table->state.getTurn() == BLACK)
    Dfpn::generateCheck<BLACK>(table->state, moves, has_pawn_checkmate);
  else
    Dfpn::generateCheck<WHITE>(table->state, moves, has_pawn_checkmate);
  for (size_t i=0; i<moves.size(); ++i)
  {
    const HashKey new_key = key.newHashWithMove(moves[i]);
    const PieceStand next_white_stand = (table->state.getTurn() == WHITE) 
      ? white_stand.nextStand(WHITE, moves[i]) : white_stand;
    DfpnRecord new_record = table->table.probe(new_key, next_white_stand);
    if (! new_record.proof_disproof.isCheckmateSuccess())
      continue;
    NumEffectState backup = table->state;
    ApplyMoveOfTurn::doMove(table->state, moves[i]);
    const int depth = andNode(new_key);
    table->state = backup;
    if (depth >= 0)
    {
      (*table)[new_key] = depth+1;
      return (*table)[new_key];
    }
  }
  if (! moves.empty())
    return -1;			// ループ迷いこみ

  (*table)[key] = 0;
  return 0;	// or node で指手がなくて詰 => 逃げてない
}

int osl::checkmate::
ProofTreeDepthDfpn::andNode(const HashKey& key) const
{
  assert(key == HashKey(table->state));
  const PieceStand white_stand = PieceStand(WHITE, table->state);
  DfpnRecord record = table->table.probe(key, white_stand);
  const Table::const_iterator p = table->find(key);
  if (p != table->end())
    return p->second;
  (*table)[key] = -1;

  int result = 0;	// and node で指手がなくて詰 => 逃げられない
  MoveVector moves;
  if (table->state.getTurn() == BLACK)
    Dfpn::generateEscape<WHITE>(table->state, true, Position(), moves);
  else
    Dfpn::generateEscape<BLACK>(table->state, true, Position(), moves);

  for (size_t i=0; i<moves.size(); ++i)
  {
    const HashKey new_key = key.newHashWithMove(moves[i]);
    NumEffectState backup = table->state;
    ApplyMoveOfTurn::doMove(table->state, moves[i]);
    const int depth = orNode(new_key);
    table->state = backup;
    if (depth < 0)
      return depth;		// loop found
    result = std::max(depth+1, result);
  }
  
  (*table)[key] = result;
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
