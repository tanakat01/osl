/* dumpPdNtesukiTable.cc
 */

#include "osl/ntesuki/dumpPdNtesukiTable.h"

/* =============================================================================
 * 細々とした処理
 */
osl::ntesuki::DumpPdNtesukiTable::
DumpPdNtesukiTable(std::ostream& os, PdNtesukiTable const& table,
		   bool verbose, int lpn)
  : os(os), table(table), verbose(verbose), LARGE_PDP_NUM(lpn)
{
}

bool osl::ntesuki::DumpPdNtesukiTable::
check_update_visited(const HashKey& hash_key,
		     const NtesukiMove& last_move)
{
  if (visited_nodes.find(hash_pos(hash_key, last_move.to())) != visited_nodes.end())
  {
    return true;
  }
  visited_nodes.insert(hash_pos(hash_key, last_move.to()));
  
  return false;
}

const char *
osl::ntesuki::DumpPdNtesukiTable::colors[] = 
  {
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
print_node(const HashKey& hash_key,
	   const NtesukiMove &last_move,
	   int cur_ntesuki,
	   bool is_attack)
{
  if (printed_nodes.find(hash_pos(hash_key, last_move.to())) != visited_nodes.end())
  {
    return;
  }
  printed_nodes.insert(hash_pos(hash_key, last_move.to()));

  const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
  assert(record);
  assert(record->getPdNtesukiResult(cur_ntesuki).isCheckmateSuccess() || verbose);

  os << "\"" <<hash_key
     << "\"\t[label=\"(A, d="
     << record->distance << ", n="
     << cur_ntesuki
     <<")\\n"
     << record->getPdNtesukiResult(cur_ntesuki)
     << "\""
     << ", color=\""
     << colors[cur_ntesuki * 2+ (is_attack ?  0 : 1)]
     << "\"];\n";
}

/* =============================================================================
 * 攻撃側の処理
 */
void
osl::ntesuki::DumpPdNtesukiTable::
attack (int min_ntesuki,
	int cur_ntesuki,
	const HashKey& key,
	const NtesukiMove& last_move,
	int depth_left)
{
  assert(key.isPlayerOfTurn(table.attacker));
  assert(cur_ntesuki >= 0); 
  if (check_update_visited(key, last_move)) return;
  const PdNtesukiRecord *record = table.find(key, last_move.to());
  assert(record);
  assert(record->getPdNtesukiResult(cur_ntesuki).isCheckmateSuccess() || verbose);


  print_node(key, last_move, cur_ntesuki, true);
  if (0 == depth_left) return;

  for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
  {
    NtesukiMove best_move = record->getBestMove(i);
    if (best_move.isInvalid()) continue;

    const HashKey child_key =
      key.newHashWithMove(best_move.getMove());
    const PdNtesukiRecord *record_child =
      table.find(child_key, best_move.to());

    if (!record_child)
    {
      std::cerr << "child not found\n"
		<< key << "\n --"
		<< best_move << " -->\n"
		<< child_key << "\n";
      return;
    }
    int child_ntesuki;
    for (child_ntesuki = 0; child_ntesuki < cur_ntesuki; ++child_ntesuki)
    {
      if (record_child->getPdNtesukiResult(child_ntesuki).isCheckmateSuccess())
	break;
    }

    if(!record_child->getPdNtesukiResult(child_ntesuki).isCheckmateSuccess())
    {
      std::cerr << best_move << "is corrupt in table\n";
      return;
    }

    os << "\"" << key
       << "\" -> \"" << child_key
       << "\"\t [label=\"" << best_move
       << "\"];\n";
    print_node(child_key, best_move, child_ntesuki, false);

    defense (min_ntesuki, child_ntesuki, child_key,
	     best_move, depth_left - 1);
  }
}
      
/* =============================================================================
 * 防御側のノードの処理
 */

void osl::ntesuki::DumpPdNtesukiTable::
defense(int min_ntesuki,
	int cur_ntesuki,
	const HashKey& key,
	const NtesukiMove& last_move,
	int depth_left)
{
  assert(key.isPlayerOfTurn(alt(table.attacker)));
  assert (cur_ntesuki >= 0);
  bool show = true;

  if (check_update_visited(key, last_move)) return;

  const PdNtesukiRecord *record = table.find(key, last_move.to());
  assert(record);
  assert(record->getPdNtesukiResult(cur_ntesuki).isCheckmateSuccess() || verbose);


  int proof = record->getPdNtesukiResult(cur_ntesuki).proof();
  int disproof = record->getPdNtesukiResult(cur_ntesuki).disproof();

  //if ((proof == 0 || disproof ==0) && verbose) return;
  if ((proof < LARGE_PDP_NUM && disproof < LARGE_PDP_NUM)
      && verbose)
  {
    show = false;
  }

  assert(record->getPdNtesukiResult(cur_ntesuki).isCheckmateSuccess() || verbose);
  if (show)
  {
    print_node(key, last_move, cur_ntesuki, false);
  }
  if (0 == depth_left) return;
  if (record->getPdNtesukiResult(cur_ntesuki) == ProofDisproof::NoEscape())
    return;
  //pass
  if (0 != cur_ntesuki && cur_ntesuki != min_ntesuki)
  {
    const Player turn = key.turn();
    const HashKey pass_key = key.newHashWithMove(Move::PASS(turn));
    const PdNtesukiRecord *record_pass =
      table.find(pass_key, Position::STAND());

    /* POSSIBLE_BUG a invalid stat was generated?
     *  If the state after pass exists and is not a checkmate success,
     *  it is highly likely to be a state where White is under check
     *  and is Black's turn. Must have a way to know what it really is.
     */
    if(record_pass &&
       record_pass->getPdNtesukiResult(cur_ntesuki - 1).isCheckmateSuccess())
    {

      assert (record_pass->getPdNtesukiResult(cur_ntesuki - 1).isCheckmateSuccess());
      if (show)
      {
	os << "\"" << key
	   << "\" -> \"" << pass_key
	   << "\"\t[color=gray, label=\"PASS\"];\n";
	print_node(pass_key, NtesukiMove(Move::PASS(turn)), cur_ntesuki - 1, true);
	attack(min_ntesuki, cur_ntesuki - 1, pass_key,
	       NtesukiMove(Move::PASS(turn)), depth_left - 1);
      }
    }
    else
    {
      /* cannot pass (under attack)
       *  TODO want to confirm it is a state under attack
       */
    }
  }

  //defence moves
  NtesukiMoveList moves = record->moves;

  for (unsigned int i = 0; i < moves.size(); ++i)
  {
    const HashKey key_child = key.newHashWithMove(moves[i].getMove());
    if (show)
    {
      os << "\"" << key
	 << "\" -> \"" << key_child
	 << "\"\t[label=\"" << moves[i]
	 << "\"];\n";
    }

    const PdNtesukiRecord *record_child =
      table.find(key_child, moves[i].to());
    if (!record_child) continue;

    if (record_child->getPdNtesukiResult(cur_ntesuki).isCheckmateSuccess()
	|| verbose)
    {
      if (show)
      {
	print_node(key_child, moves[i], cur_ntesuki, true);
      }
      attack(min_ntesuki, cur_ntesuki, key_child, moves[i], depth_left - 1);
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
  os << "\n";
  const PdNtesukiRecord *record = table.find(key, Position::STAND());
  unsigned int cur_ntesuki;
  for (cur_ntesuki = 0;
       cur_ntesuki <  PdNtesukiRecord::SIZE;
       ++cur_ntesuki)
  {
    if ((record->getPdNtesukiResult(cur_ntesuki)).isCheckmateSuccess()) break;
  }

  if (PdNtesukiRecord::SIZE == cur_ntesuki)
  {
    //ntesuki がなかった
    if (!verbose)
      return;
    else
      cur_ntesuki = PdNtesukiRecord::SIZE - 1;
  }
  os << "digraph ntesuki {\n"
     << "	  node [color=lightblue2, style=filled];\n";
  const Player last_turn = alt(key.turn());
  if (start_from_attack)
    attack(min_ntesuki, cur_ntesuki,
	   key, NtesukiMove(Move::PASS(last_turn)), depth);
  else
    defense(min_ntesuki, cur_ntesuki,
	    key, NtesukiMove(Move::PASS(last_turn)), depth);

  os << "}\n";
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
