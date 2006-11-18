/* dumpPdNtesukiTable.cc
 */

#include "osl/ntesuki/dumpProofTree.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

/* =============================================================================
 * 細々とした処理
 */
osl::ntesuki::DumpProofTree::
DumpProofTree(std::ostream& os,
	      PdNtesukiTable const& table,
	      NtesukiMoveGenerator *mg,
	      NumEffectState *state,
	      bool verbose)
  : os(os), table(table), mg(mg), state(state), verbose(verbose)
{
  node_count[0] = 0;
  node_count[1] = 0;
}

osl::ntesuki::DumpProofTree::
~DumpProofTree()
{
  if (verbose)
  {
    std::cerr << "~DumpProofTree\t"
	      << node_count[0] << "/"
	      << node_count[1] << "\n";
  }
}

bool osl::ntesuki::DumpProofTree::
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
osl::ntesuki::DumpProofTree::colors[] = 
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
osl::ntesuki::DumpProofTree::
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
      os << i << "  "
	 << record->getValueSlow(BLACK, i) << " "
	 << record->getValueSlow(WHITE, i) << "\\n";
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
osl::ntesuki::DumpProofTree::
attack(int min_ntesuki,
       int pass_left,
       const HashKey& key,
       const PdNtesukiRecord* record,
       const NtesukiMove& last_move,
       int depth_left)
{
  const Player attacker = key.turn();

  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 
  assert(record);
  assert(record->getValueSlow(attacker, pass_left).isCheckmateSuccess());

  if (check_update_visited(key)) return;
  if (0 == depth_left) return;

  node_count[pass_left]++;

  const NtesukiMove& move = record->getBestMoveSlow(attacker, pass_left);
  if (move.isInvalid()) return;

  const HashKey key_child = key.newHashWithMove(move.getMove());
  const PdNtesukiRecord *record_child = move.getRecord();
  if (move.isImmediateCheckmate())
  {
    print_node(key, key_child, record_child, move, 0, false);
    return;
  }

  if (NULL == record_child) return;

  int child_ntesuki = 0;
  for (; child_ntesuki < pass_left; child_ntesuki++)
  {
    if (record_child->getValueSlow(attacker, child_ntesuki)
	.isCheckmateSuccess())
    {
      break;
    }
  }
  print_node(key, key_child, record_child, move, child_ntesuki, false);
  defense(min_ntesuki, child_ntesuki, key_child, record_child,
	  move, depth_left - 1);
}
      
/* =============================================================================
 * 防御側のノードの処理
 */

void osl::ntesuki::DumpProofTree::
defense(int min_ntesuki,
	int pass_left,
	const HashKey& key,
	const PdNtesukiRecord *record,
	const NtesukiMove& last_move,
	int depth_left)
{
  const Player attacker = alt(key.turn());
  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 
  assert(record);
  assert(record->getValueSlow(attacker, pass_left).isCheckmateSuccess());


  if (check_update_visited(key)) return;
  if (0 == depth_left) return;

  node_count[pass_left]++;

  if (record->getValueSlow(attacker, pass_left)
      == ProofDisproof::NoEscape()) return;

  //defence moves
  NtesukiMoveList moves;
  mg->generateSlow(state->getTurn(), *state, moves);

  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& move = *move_it;

    assert (move.isPass() || move.isNormal());

    size_t child_ntesuki = 0;
    for (; child_ntesuki < PdNtesukiRecord::SIZE; child_ntesuki++)
    {
      if (move.isCheckmateSuccessSlow(attacker, child_ntesuki)) break;
    }

    if (move.isPass()) child_ntesuki--;

    if (child_ntesuki == PdNtesukiRecord::SIZE)
    {
      child_ntesuki = PdNtesukiRecord::SIZE - 1;
    }

    const HashKey key_child = key.newHashWithMove(move.getMove());
    const PdNtesukiRecord *record_child = move.getRecord();
    
    if (!record_child)
    {
      /* In serveral cases, this move might not be searched.
       *  e.g.this is a check move and no inversions are searched
       */
      continue;
    }

    print_node(key, key_child, record_child, move, child_ntesuki, true);

    if (record_child->getValueSlow(attacker, child_ntesuki)
	.isCheckmateSuccess())
      attack(min_ntesuki, child_ntesuki, key_child, record_child,
	     move, depth_left - 1);
  }//for each moves
}

/* =============================================================================
 * 外から呼び出される関数
 */
void osl::ntesuki::DumpProofTree::
dump(int min_ntesuki, int depth,
     const HashKey key, bool start_from_attack)
{
  const Player attacker = start_from_attack ? key.turn() : alt(key.turn());

  os << "\n";
  const PdNtesukiRecord *record = table.find(key);
  unsigned int pass_left;
  for (pass_left = 0;
       pass_left <  PdNtesukiRecord::SIZE;
       ++pass_left)
  {
    if ((record->getValueSlow(attacker, pass_left)).isCheckmateSuccess()) break;
  }

  if (PdNtesukiRecord::SIZE == pass_left)
  {
    //ntesuki がなかった
    if (!verbose)
      return;
    else
      pass_left = PdNtesukiRecord::SIZE - 1;
  }
  os << "digraph ntesuki {\n"
     << "	  node [color=lightblue2, style=filled];\n";
  const Player last_turn = alt(key.turn());
  const NtesukiMove last_move = NtesukiMove(Move::PASS(last_turn));

  if (start_from_attack)
  {
    print_node(HashKey(), key, record, last_move, pass_left, true);
    attack(min_ntesuki, pass_left, key, record,
	   last_move, depth);
  }
  else
  {
    print_node(HashKey(), key, record, last_move, pass_left, false);
    defense(min_ntesuki, pass_left, key, record,
	    last_move, depth);
  }

  os << "}\n";
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
