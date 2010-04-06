/* proofTreeDepthDfpn.cc
 */
#include "osl/checkmate/proofTreeDepthDfpn.h"
#include "osl/checkmate/dfpn.h"
#include "osl/checkmate/dfpnRecord.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/container/moveVector.h"
#include "osl/stl/hash_map.h"
#include "osl/stl/slist.h"
#include "osl/apply_move/applyMove.h"
#include "osl/stat/average.h"
#include <boost/foreach.hpp>
#include <iostream>
/**
 * 深さを記憶するテーブル.
 * -1 は探索中
 */
struct osl::checkmate::ProofTreeDepthDfpn::Table
{
  boost::scoped_array<NumEffectState> state;
  typedef osl::hash_map<HashKey, std::pair<int, Move> > map_t;
  typedef std::pair<const HashKey, std::pair<int, Move> > entry_t;
  typedef slist<const entry_t*> list_t;
  typedef hash_map<BoardKey, list_t> index_t;
  map_t depth_table;
  index_t depth_index;
  const DfpnTable& table;
  enum { LogSize=10 };
  CArray<CArray<stat::Average,8>,LogSize> proof_nodes, disproof_nodes;
  CArray<stat::Average,LogSize> proof_branch, disproof_branch;
  Table(const DfpnTable& t) : state(new NumEffectState[Dfpn::MaxDepth]), table(t)
  {
  }
  ~Table()
  {
#ifdef DFPN_STAT
    for (size_t l=0; l<proof_nodes.size(); ++l) {
      double proof_total=0, disproof_total=0;
      std::cerr << "log10 = " << l << "  " << exp10(l) << "\n";
      std::cerr << "or node "
		<< proof_branch[l].getAverage() << " " << proof_branch[l].numElements() << "\n";
      for (size_t i=0; i<proof_nodes[l].size(); ++i) {
	proof_total += proof_nodes[l][i].getAverage();
	std::cerr << ' ' << proof_nodes[l][i].getAverage();
      }
      std::cerr << "\n";
      for (size_t i=0; i<proof_nodes[l].size(); ++i)
	std::cerr << ' ' << proof_nodes[l][i].getAverage()/proof_total*100.0;
      std::cerr << "\nand node"
		<< disproof_branch[l].getAverage() << " " << disproof_branch[l].numElements() << "\n";;
      for (size_t i=0; i<disproof_nodes[l].size(); ++i) {
	disproof_total += disproof_nodes[l][i].getAverage();
	std::cerr << ' ' << disproof_nodes[l][i].getAverage();
      }
      std::cerr << "\n";
      for (size_t i=0; i<disproof_nodes[l].size(); ++i)
	std::cerr << ' ' << disproof_nodes[l][i].getAverage()/disproof_total*100.0;
      std::cerr << "\n";
    }
#endif
  }
  void store(const HashKey& key, int depth, Move best_move=Move()) 
  {
    depth_table[key] = std::make_pair(depth, best_move);
    const entry_t& e = *depth_table.find(key);
    depth_index[key.boardKey()].push_front(&e);
  }
  bool find(const HashKey& key, int& depth, Move& best_move) const
  {
    map_t::const_iterator p=depth_table.find(key);
    if (p == depth_table.end())
      return false;
    depth = p->second.first;
    best_move = p->second.second;
    return true;
  }
  bool expectMoreDepth(Player attack, const HashKey& key, int depth) const
  {
    index_t::const_iterator p=depth_index.find(key.boardKey());
    if (p == depth_index.end())
      return true;
    BOOST_FOREACH(const entry_t *q, p->second) {
      assert(q->first.boardKey() == key.boardKey());
      if (attack == BLACK) {
	if (q->first.blackStand().isSuperiorOrEqualTo(key.blackStand())) {
	  if (q->second.first >= depth)
	    return true;
	} else if (q->second.first < depth)
	  return false;
      }
      else {
	if (q->first.blackStand().isSuperiorOrEqualTo(key.blackStand())) {
	  if (q->second.first < depth)
	    return false;
	} else if (q->second.first >= depth)
	  return true;
      }
    }
    return true;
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
  table->state[0] = state;
  return (is_or_node ? orNode(key, dummy) : andNode(key, dummy));
}

void osl::checkmate::
ProofTreeDepthDfpn::retrievePV
(const state::NumEffectState& src, bool is_or_node,
 vector<Move>& pv) const
{
  table->state[0] = src;
  HashKey key(table->state[0]);
  pv.clear();
  for (int i=0; i<Dfpn::MaxDepth; ++i) {
    Move next;
    int depth;
    if (is_or_node ^ (i%2))
      depth = orNode(key, next);
    else
      depth = andNode(key, next);
    if (! next.isNormal())
      return;
    pv.push_back(next);
    ApplyMoveOfTurn::doMove(table->state[0], next);
    key = key.newMakeMove(next);
  }
}

int osl::checkmate::
ProofTreeDepthDfpn::orNode(const HashKey& key, Move& best_move, int height) const
{
  assert(key == HashKey(table->state[height]));  
  best_move = Move();
  if (height >= Dfpn::MaxDepth)
    return -1;

  // always test ImmediateCheckmate since users do not want to see redundant solutions
  FixedDepthSearcher fixed_searcher(table->state[height]);
  ProofDisproof pdp = fixed_searcher.hasCheckmateMoveOfTurn(0, best_move);
  if (pdp.isCheckmateSuccess()) {
    table->store(key, 1, best_move);
    return 1;
  }
  pdp = fixed_searcher.hasCheckmateMoveOfTurn(2, best_move);
  if (pdp.isCheckmateSuccess()) {
    table->store(key, 3, best_move);
    return 3;
  }

  const PieceStand white_stand = PieceStand(WHITE, table->state[height]);
  DfpnRecord record = table->table.probe(key, white_stand);
  if (! record.proof_disproof.isCheckmateSuccess()) {
    table->store(key, 5, Move()); // XXX
    return 5;
  }
  {
    int recorded;
    if (table->find(key, recorded, best_move)) 
      return recorded;
  }
  table->store(key, -1, Move());

  if (! record.best_move.isNormal())
  {
    // XXX // ImmediateCheckmate
    table->store(key, 1, Move());
  }

  const HashKey best_new_key = key.newHashWithMove(record.best_move);
  const PieceStand next_white_stand = (table->state[height].getTurn() == WHITE) 
    ? white_stand.nextStand(WHITE, record.best_move) : white_stand;
  DfpnRecord new_record = table->table.probe(best_new_key, next_white_stand);
  if (! new_record.proof_disproof.isCheckmateSuccess())
    new_record = table->table.findProofOracle(best_new_key, next_white_stand, record.best_move);
  if (new_record.proof_disproof.isCheckmateSuccess()) {
    table->state[height+1] = table->state[height];
    ApplyMoveOfTurn::doMove(table->state[height+1], record.best_move);
    Move dummy;
    const int depth = andNode(best_new_key, dummy, height+1);
    if (depth >= 0)
    {
      // count visited nodes
      {
	boost::scoped_ptr<Dfpn::DfpnMoveVector> moves(new Dfpn::DfpnMoveVector);
	bool dummy;
	if (table->state[height].getTurn() == BLACK)
	  Dfpn::generateCheck<BLACK>(table->state[height], *moves, dummy);
	else
	  Dfpn::generateCheck<WHITE>(table->state[height], *moves, dummy);
	vector<int64_t> expanded;
	int64_t best_node_expand = 0;
	for (size_t i=0; i<moves->size(); ++i)
	{
	  const HashKey new_key = key.newHashWithMove((*moves)[i]);
	  if (new_key == best_new_key) 
	    best_node_expand = table->table.estimateNodeCount(new_key, true);
	  else
	    expanded.push_back(table->table.estimateNodeCount(new_key));
	}
	const int l = std::min((int)Table::LogSize,(int)floor(log10(best_node_expand+1)));
	table->proof_nodes[l][0].add(best_node_expand);
	std::sort(expanded.begin(), expanded.end(), std::greater<int64_t>());
	for (size_t i=0; i<expanded.size(); ++i) 
	  table->proof_nodes[l][1+std::min(i,table->proof_nodes[l].size()-2)].add(expanded[i]);
	table->proof_branch[l].add(expanded.size()+1);
      }

      best_move = record.best_move;
      table->store(key, depth+1, best_move);
      return depth+1;
    }
  }
  return 0;
}

int osl::checkmate::
ProofTreeDepthDfpn::andNode(const HashKey& key, Move& best_move, int height) const
{
  best_move = Move();
  if (height >= Dfpn::MaxDepth)
    return -1;
  const PieceStand white_stand = PieceStand(WHITE, table->state[height]);
  DfpnRecord record = table->table.probe(key, white_stand);
  {
    int recorded;
    if (table->find(key, recorded, best_move)) 
      return recorded;
  }
  table->store(key, -1, Move());

  int result = 0;	// and node で指手がなくて詰 => 逃げられない
  boost::scoped_ptr<Dfpn::DfpnMoveVector> moves(new Dfpn::DfpnMoveVector);
  if (table->state[height].getTurn() == BLACK)
    Dfpn::generateEscape<WHITE>(table->state[height], true, Position(), *moves);
  else
    Dfpn::generateEscape<BLACK>(table->state[height], true, Position(), *moves);

  vector<int64_t> expanded; // count visited nodes
  for (size_t i=0; i<moves->size(); ++i)
  {
    const HashKey new_key = key.newHashWithMove((*moves)[i]);
    expanded.push_back(table->table.estimateNodeCount(new_key));

    if (i > 0 && ! table->expectMoreDepth(alt((*moves)[i].player()), new_key, result))
      continue;
    table->state[height+1] = table->state[height];
    ApplyMoveOfTurn::doMove(table->state[height+1], (*moves)[i]);
    Move dummy;
    const int depth = orNode(new_key, dummy, height+1);
    if (depth < 0) {
      return depth;		// loop found
    }
    if (result < depth+1) {
      result = depth+1;
      best_move = (*moves)[i];
    }
  }
  if (! expanded.empty()) {
    std::sort(expanded.begin(), expanded.end(), std::greater<int64_t>());
    const int l = std::min((int)Table::LogSize,(int)floor(log10(expanded[0]+1)));
    for (size_t i=0; i<expanded.size(); ++i) 
      table->disproof_nodes[l][std::min(i,table->disproof_nodes[l].size()-1)].add(expanded[i]);
    table->disproof_branch[l].add(expanded.size());
  }
  table->store(key, result, best_move);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
