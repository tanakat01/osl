/* dumpPdNtesukiTable.cc
 */

#include "osl/ntesuki/dumpPdNtesukiTable.h"

/* =============================================================================
 * 細々とした処理
 */
osl::ntesuki::DumpPdNtesukiTable::
DumpPdNtesukiTable(std::ostream& os, PdNtesukiTable const& table,
		   bool verbose, int lpn)
  : os(os), table(table), verbose(verbose), large_proof_num(lpn)
{
}

bool osl::ntesuki::DumpPdNtesukiTable::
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
osl::ntesuki::DumpPdNtesukiTable::colors[] = 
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
osl::ntesuki::DumpPdNtesukiTable::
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
     << "\"\t[label=\"(A, d="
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
     << colors[pass_left * 2+ (is_attack ?  1 : 2)]
     << "\"];\n";
}

/* =============================================================================
 * 攻撃側の処理
 */
void
osl::ntesuki::DumpPdNtesukiTable::
attack (int min_ntesuki,
	int pass_left,
	const HashKey& key,
	const PdNtesukiRecord* record,
	const NtesukiMove& last_move,
	int depth_left)
{
  const Player attacker = key.turn();
  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 
  if (check_update_visited(key)) return;

  assert(record);
  assert(verbose ||
	 record->getValueSlow(attacker, pass_left).isCheckmateSuccess());

  if (0 == depth_left) return;

  Player player = attacker;
  for (int i = 0; i < 2; i++)
  {
    NtesukiMoveList moves = record->movesSlow(player);
    for (NtesukiMoveList::const_iterator move_it = moves.begin();
	 move_it != moves.end(); move_it++)
    {
      const NtesukiMove& move = *move_it;
      if (move.isInvalid()) continue;

      size_t child_ntesuki = 0;
      for (; child_ntesuki < PdNtesukiRecord::SIZE; child_ntesuki++)
      {
	if (move.isCheckmateSuccessSlow(attacker, child_ntesuki)) break;
      }

      if (child_ntesuki == PdNtesukiRecord::SIZE)
      {
	if (!verbose) continue;
	child_ntesuki = PdNtesukiRecord::SIZE - 1;
      }

      const HashKey key_child = key.newHashWithMove(move.getMove());
      const PdNtesukiRecord *record_child = move.getRecord();

      if (move.isImmediateCheckmate())
      {
	print_node(key, key_child, record_child, move, 0, false);
	return;
      }
      assert(verbose || record_child);

      if (verbose &&
	  (!record_child ||
	   (record_child->getValueSlow(attacker, child_ntesuki).proof() < large_proof_num &&
	    record_child->getValueSlow(attacker, child_ntesuki).disproof() < large_proof_num)))
	continue;
      print_node(key, key_child, record_child, move, child_ntesuki, false);
      if (record_child)
      {
	defense (min_ntesuki, child_ntesuki, key_child, record_child,
		 move, depth_left - 1);
      }
    }
    player = alt(player);
  }//for i = 0 to 1
}
      
/* =============================================================================
 * 防御側のノードの処理
 */

void osl::ntesuki::DumpPdNtesukiTable::
defense(int min_ntesuki,
	int pass_left,
	const HashKey& key,
	const PdNtesukiRecord *record,
	const NtesukiMove& last_move,
	int depth_left)
{
  const Player attacker = alt(key.turn());
  const Player defender = key.turn();
  assert(pass_left >= 0); 
  assert(pass_left < (int)PdNtesukiRecord::SIZE); 

  if (check_update_visited(key)) return;

  assert(record);
  assert(verbose ||
	 record->getValueSlow(attacker, pass_left).isCheckmateSuccess());


  if (0 == depth_left) return;
  if (record->getValueSlow(attacker, pass_left)
      == ProofDisproof::NoEscape()) return;

  //defence moves
  NtesukiMoveList moves = record->movesSlow(defender);
  for (NtesukiMoveList::const_iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    const NtesukiMove& move = *move_it;
    if (move.isAttackBack())
    {
      /* We show nothing for attack-backs
       */
      continue;
    }
    assert (move.isPass() || move.isNormal());

    size_t child_ntesuki = 0;
    for (; child_ntesuki < PdNtesukiRecord::SIZE; child_ntesuki++)
    {
      if (move.isCheckmateSuccessSlow(attacker, child_ntesuki)) break;
    }

    if (move.isPass()) child_ntesuki--;
    if (child_ntesuki == PdNtesukiRecord::SIZE)
    {
      if (!verbose) continue;
      child_ntesuki = PdNtesukiRecord::SIZE - 1;
    }

    const HashKey key_child = key.newHashWithMove(move.getMove());
    const PdNtesukiRecord *record_child = move.getRecord();

    assert(verbose ||
	   (record_child &&
	    record_child->getValueSlow(attacker, child_ntesuki).isCheckmateSuccess()));

    if (verbose &&
	(!record_child ||
	 (record_child->getValueSlow(attacker, child_ntesuki).proof() < large_proof_num &&
	  record_child->getValueSlow(attacker, child_ntesuki).disproof() < large_proof_num)))
      continue;
    print_node(key, key_child, record_child, move, child_ntesuki, true);
    if (record_child)
    {
      attack(min_ntesuki, child_ntesuki, key_child, record_child,
	     move, depth_left - 1);
    }
  }//for each moves
}

/* =============================================================================
 * 外から呼び出される関数
 */
void osl::ntesuki::DumpPdNtesukiTable::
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
