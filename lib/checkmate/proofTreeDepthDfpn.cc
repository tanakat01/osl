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
  : public osl::hash_map<HashKey, std::pair<int, Move> >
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
  Move dummy;
  table->state = state;
  return (is_or_node ? orNode(key, dummy) : andNode(key, dummy));
}

void osl::checkmate::
ProofTreeDepthDfpn::retrievePV
(const state::NumEffectState& src, bool is_or_node,
 vector<Move>& pv) const
{
  table->state = src;
  HashKey key(table->state);
  pv.clear();
  for (int i=0; i<Dfpn::MaxDepth; ++i) {
    Move next;
    int depth;
    if (is_or_node ^ (i%2))
      depth = orNode(key, next);
    else
      depth = andNode(key, next);
    // std::cerr << "hello " << i << ' ' << key << ' ' << depth << ' ' << next << "\n";
    if (! next.isNormal())
      return;
    pv.push_back(next);
    ApplyMoveOfTurn::doMove(table->state, next);
    key = key.newMakeMove(next);
  }
}

int osl::checkmate::
ProofTreeDepthDfpn::orNode(const HashKey& key, Move& best_move, int height) const
{
  assert(key == HashKey(table->state));  
  best_move = Move();
  const PieceStand white_stand = PieceStand(WHITE, table->state);
  DfpnRecord record = table->table.probe(key, white_stand);
  if (! record.proof_disproof.isCheckmateSuccess()) {
    // todo test immediate checkmate
    best_move = Move();
    return 1;
  }
  const Table::const_iterator p = table->find(key);
  if (p != table->end()) {
    best_move = p->second.second;
    return p->second.first;
  }
  (*table)[key] = std::make_pair(-1, Move());

  if (! record.best_move.isNormal())
  {
    // XXX // ImmediateCheckmate
    (*table)[key] = std::make_pair(1, Move());
    return 1;
  }
  boost::scoped_ptr<MoveVector> moves(new MoveVector);
  if (table->state.getTurn() == BLACK)
    Dfpn::generateCheck<BLACK>(table->state, *moves);
  else
    Dfpn::generateCheck<WHITE>(table->state, *moves);

  // try best_move first
  {
    MoveVector::iterator p = std::find(moves->begin(), moves->end(), record.best_move);
    if (p == moves->end())
      return -1; // 不整合
    std::swap(*moves->begin(), *p);
  }
  boost::scoped_ptr<NumEffectState> backup(new NumEffectState);
  for (size_t i=0; i<moves->size(); ++i)
  {
    const HashKey new_key = key.newHashWithMove((*moves)[i]);
    const PieceStand next_white_stand = (table->state.getTurn() == WHITE) 
      ? white_stand.nextStand(WHITE, (*moves)[i]) : white_stand;
    DfpnRecord new_record = table->table.probe(new_key, next_white_stand);
    if (! new_record.proof_disproof.isCheckmateSuccess() && new_record.node_count > 1)
      continue;
    *backup = table->state;
    ApplyMoveOfTurn::doMove(table->state, (*moves)[i]);
    Move dummy;
    const int depth = andNode(new_key, dummy, height+1);
    table->state = *backup;
    if (depth >= 0)
    {
      best_move = (*moves)[i];
      (*table)[key] = std::make_pair(depth+1, best_move);
      return depth+1;
    }
  }
  if (! moves->empty())
    return -1;			// ループ迷いこみ

  (*table)[key] = std::make_pair(0, Move());
  return 0;	// or node で指手がなくて詰 => 逃げてない
}

int osl::checkmate::
ProofTreeDepthDfpn::andNode(const HashKey& key, Move& best_move, int height) const
{
  best_move = Move();
  const PieceStand white_stand = PieceStand(WHITE, table->state);
  DfpnRecord record = table->table.probe(key, white_stand);
  const Table::const_iterator p = table->find(key);
  if (p != table->end()) {
    best_move = p->second.second;
    return p->second.first;
  }
  (*table)[key] = std::make_pair(-1, Move());

  int result = 0;	// and node で指手がなくて詰 => 逃げられない
  boost::scoped_ptr<MoveVector> moves(new MoveVector);
  if (table->state.getTurn() == BLACK)
    Dfpn::generateEscape<WHITE>(table->state, true, Position(), *moves);
  else
    Dfpn::generateEscape<BLACK>(table->state, true, Position(), *moves);

  boost::scoped_ptr<NumEffectState> backup(new NumEffectState);
  for (size_t i=0; i<moves->size(); ++i)
  {
    const HashKey new_key = key.newHashWithMove((*moves)[i]);
    *backup = table->state;
    ApplyMoveOfTurn::doMove(table->state, (*moves)[i]);
    Move dummy;
    const int depth = orNode(new_key, dummy, height+1);
    table->state = *backup;
    if (depth < 0) {
      return depth;		// loop found
    }
    if (result < depth+1) {
      result = depth+1;
      best_move = (*moves)[i];
    }
  }
  
  (*table)[key] = std::make_pair(result, best_move);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
