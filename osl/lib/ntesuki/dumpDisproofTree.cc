/* dumpPdNtesukiTable.cc
 */

#include "osl/ntesuki/dumpDisproofTree.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

/* =============================================================================
 * 細々とした処理
 */
osl::ntesuki::DumpDisproofTree::
DumpDisproofTree(std::ostream& os,
		 PdNtesukiTable const& table,
		 NtesukiMoveGenerator *mg,
		 NumEffectState *state,
		 bool verbose)
  : os(os), table(table), mg(mg), state(state), verbose(verbose)
{
  node_count[0] = 0;
  node_count[1] = 0;
}

osl::ntesuki::DumpDisproofTree::
~DumpDisproofTree()
{
  if (verbose)
  {
    std::cerr << "~DumpDisproofTree\t"
	      << node_count[0] << "/"
	      << node_count[1] << "\n";
  }
}

bool osl::ntesuki::DumpDisproofTree::
check_update_visited(const HashKey& key)
{
  if (visited_nodes.find(key) != visited_nodes.end())
  {
    return true;
  }
  visited_nodes.insert(key);
  
  return false;
}

const char *
osl::ntesuki::DumpDisproofTree::colors[] = 
  {
    "white",
    "red",
    "blue",
    "lightpink1",
    "lightblue1",
    "lightpink2",
    "lightblue2",
    "lightpink3",
    "lightblue3",
    "lightpink4",
    "lightblue4"
  };

void
osl::ntesuki::DumpDisproofTree::
print_node(const HashKey& parent,
	   const HashKey& key,
	   const PdNtesukiRecord* record,
	   const NtesukiMove &last_move,
	   int pass_left,
	   bool is_attack)
{
  std::string edge_color = "";
  if (parent != HashKey())
  {
    if (last_move.isPass()) edge_color = "color=gray, ";
    os << "\"" << parent
       << "\" -> \"" << key
       << "\"\t [" << edge_color
       << "label=\"" << last_move
       << "\"];\n";
  }

  if (printed_nodes.find(key) != visited_nodes.end())
  {
    return;
  }
  printed_nodes.insert(key);

  int distance = record ? record->distance : -1;

  os << "\"" << key
     << "\"\t[label=\"("
     << (is_attack ? "A" : "D")
     << ", d="
     << distance << ", n="
     << pass_left
     <<")\\n";
  if (record)
  {
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; i++)
    {
      os << i << "  ";
      if (record->hasLoop<BLACK>(i))
      {
	os << "Loop ";
      }
      else
      {
	os << record->getValueSlow(BLACK, i) << " ";
      }

      if (record->hasLoop<WHITE>(i))
      {
	os << "Loop\\n";
      }
      else
      {
	os << record->getValueSlow(WHITE, i) << "\\n";
      }
    }
  }
  else if (pass_left == 0)
  {
    os << ProofDisproof::NoEscape();
  }
  os     << "\""
     << ", color=\""
     << colors[pass_left * 2+ (is_attack ?  2 : 1)]
     << "\"];\n";
}

/* =============================================================================
 * 攻撃側の処理
 */
void
osl::ntesuki::DumpDisproofTree::
attack(int min_ntesuki,
       int pass_left,
       const PdNtesukiRecord* record,
       int depth_left)
{
  //const Player attacker = key.turn();
  const HashKey& key = record->key;

  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 
  assert(record);


  if (check_update_visited(key)) return;
  if (0 == depth_left) return;

  node_count[pass_left]++;

  //attack moves
  //defence moves
  NtesukiMoveList moves;
  mg->generateSlow(state->getTurn(), *state, moves);

  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& move = *move_it;
    if (move.isPass()) continue;
    if (pass_left == 0 && !move.isCheck()) continue;

    const PdNtesukiRecord *record_child = move.getRecord();
    if (!record_child) continue;
    const HashKey key_child = record_child->key;

    print_node(key, key_child, record_child, move, pass_left, true);

    defense(min_ntesuki, pass_left, record_child, depth_left - 1);
  }//for each moves
}
      
/* =============================================================================
 * 防御側のノードの処理
 */

void osl::ntesuki::DumpDisproofTree::
defense(int min_ntesuki,
	int pass_left,
	const PdNtesukiRecord *record,
	int depth_left)
{
  const HashKey& key = record->key;
  const Player attacker = alt(key.turn());

  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 
  assert(record);

  if (check_update_visited(key)) return;
  if (0 == depth_left) return;

  node_count[pass_left]++;

  const NtesukiMove& best_move = record->getBestMoveSlow(attacker, pass_left);
  NtesukiMove move = NtesukiMove::INVALID();
  const PdNtesukiRecord *record_child = NULL;
  if (best_move.isValid())
  {
    move = best_move;
    record_child = best_move.getRecord();
  }
  else
  {
    NtesukiMoveList moves;
    mg->generateSlow(state->getTurn(), *state, moves);

    for (NtesukiMoveList::const_iterator move_it = moves.begin();
	 move_it != moves.end(); move_it++)
    {
      const PdNtesukiRecord *record_child = move_it->getRecord();
      if (!record_child) continue;

      if (record_child->hasLoop<BLACK>(pass_left))
      {
	move = *move_it;
	break;
      }
    }
    record_child = move.getRecord();
  }
  assert(!move.isInvalid());

  if(!record_child)
  {
    return;
  }
  const HashKey key_child = record_child->key;

  int child_ntesuki = pass_left;
  if (move.isPass()) child_ntesuki--;
  print_node(key, key_child, record_child, move, child_ntesuki, false);
  attack(min_ntesuki, child_ntesuki, record_child, depth_left - 1);
}

/* =============================================================================
 * 外から呼び出される関数
 */
void osl::ntesuki::DumpDisproofTree::
dump(int min_ntesuki, int depth,
     const HashKey key, bool start_from_attack)
{
  const Player attacker = start_from_attack ? key.turn() : alt(key.turn());

  os << "\n";
  const PdNtesukiRecord *record = table.find(key);
  int pass_left;
  for (pass_left = 0;
       pass_left < (int)PdNtesukiRecord::SIZE;
       ++pass_left)
  {
    if (!record->getValueSlow(attacker, pass_left)
	.isCheckmateFail()) break;
  }
  pass_left--;
  if(pass_left < 0) pass_left = 0;

  os << "digraph ntesuki {\n"
     << "	  node [color=lightblue2, style=filled];\n";
  const Player last_turn = alt(key.turn());
  const NtesukiMove last_move = NtesukiMove(Move::PASS(last_turn));

  if (start_from_attack)
  {
    print_node(HashKey(), key, record, last_move, pass_left, true);
    attack(min_ntesuki, pass_left, record, depth);
  }
  else
  {
    print_node(HashKey(), key, record, last_move, pass_left, false);
    defense(min_ntesuki, pass_left, record, depth);
  }

  os << "}\n";
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
