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
			   const Move &last_move)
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
	   const Move &last_move,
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
  assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);

  os << "\"" <<hash_key
     << "\"\t[label=\"(A, d="
     << record->distance << ", n="
     << cur_ntesuki
     <<")\\n"
     << (*record)[cur_ntesuki]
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
	const HashKey& hash_key,
	const Move last_move,
	int depth_left)
{
  bool show = true;

  assert (cur_ntesuki >= 0); 
  if (check_update_visited(hash_key, last_move)) return;


  const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
  assert(record);
  assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);

  int proof = (*record)[cur_ntesuki].proof();
  int disproof = (*record)[cur_ntesuki].disproof();

  //if ((proof == 0 || disproof ==0) && verbose) return;
  if ((proof < LARGE_PDP_NUM && disproof < LARGE_PDP_NUM)
      && verbose)
  {
    show = false;
  }


  if (show)
  {
    print_node(hash_key, last_move, cur_ntesuki, true);
  }
  if (0 == depth_left) return;
	
  MoveVector moves = (0 == cur_ntesuki) ?
    record->moves_checkmate : record->moves_ntesuki;

  if (moves.empty())
  {
    if (0 != cur_ntesuki)
    {
      cur_ntesuki = 0;
      moves = record->moves_checkmate;
    }
  }

  assert(!moves.empty() || verbose);
  for (unsigned int i = 0; i < moves.size(); ++i)
  {
    const HashKey child_hash_key = hash_key.newHashWithMove(moves[i]);
    const PdNtesukiRecord *record_child =
      table.find(child_hash_key, moves[i].to());
	  
    if (!record_child) continue;
    if (((*record_child)[0]).isPawnDropFoul(moves[i])) continue;
	  
    int child_ntesuki = 0;
    for (;!((*record_child)[child_ntesuki]).isCheckmateSuccess() &&
	   child_ntesuki < cur_ntesuki;
	 ++child_ntesuki)
    {
    }

    if (((*record_child)[child_ntesuki]).isCheckmateSuccess())
    {
      if (record->bestMove != moves[i])
	std::cerr << "not best move!?\n"
		  << record->bestMove << "\t!=\t"
		  << moves[i] << "\n";
      if (show)
      {
	os << "\"" << hash_key
	   << "\" -> \"" << child_hash_key
	   << "\"\t [label=\"" << moves[i]
	   << "\"];\n";
	print_node(child_hash_key, moves[i], child_ntesuki, false);
      }

      defense (min_ntesuki, child_ntesuki, child_hash_key,
	       moves[i], depth_left - 1);
      if (!verbose) return;
    }
    else if (verbose)
    {
      if (show)
      {
	os << "\"" << hash_key
	   << "\" -> \"" << child_hash_key
	   << "\"\t [label=\"" << moves[i]
	   << "\", color=deepskyblue];\n";
	print_node(child_hash_key, moves[i], cur_ntesuki, false);
      }
      defense (min_ntesuki, child_ntesuki, child_hash_key,
	       moves[i], depth_left - 1);
    }
  }//for each move
  assert(verbose);
}
      
/* =============================================================================
 * 防御側のノードの処理
 */

void osl::ntesuki::DumpPdNtesukiTable::
defense(int min_ntesuki,
	int cur_ntesuki,
	const HashKey hash_key,
	const Move last_move,
	int depth_left)
{
  bool show = true;

  assert (cur_ntesuki >= 0);
  if (check_update_visited(hash_key, last_move)) return;

  const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
  assert(record);
  assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);


  int proof = (*record)[cur_ntesuki].proof();
  int disproof = (*record)[cur_ntesuki].disproof();

  //if ((proof == 0 || disproof ==0) && verbose) return;
  if ((proof < LARGE_PDP_NUM && disproof < LARGE_PDP_NUM)
      && verbose)
  {
    show = false;
  }

  assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);
  if (show)
  {
    print_node(hash_key, last_move, cur_ntesuki, false);
  }
  if (0 == depth_left) return;
	
  //pass
  if (0 != cur_ntesuki && cur_ntesuki != min_ntesuki)
  {
    const HashKey pass_hash_key = hash_key.newHashWithMove(Move::PASS());
    const PdNtesukiRecord *record_pass = table.find(pass_hash_key, Position::STAND());

    if(record_pass)
    {
      if (show)
      {
	os << "\"" << hash_key
	   << "\" -> \"" << pass_hash_key
	   << "\"\t[color=gray, label=\"PASS\"];\n";
	print_node(pass_hash_key, Move::PASS(), cur_ntesuki - 1, true);
	attack(min_ntesuki, cur_ntesuki - 1, pass_hash_key, Move::PASS(), depth_left - 1);
      }
    }
    else
    {
      //cannot pass (under attack)
      //assert(verbose);
    }
  }

  //defence moves
  MoveVector moves;
  if (!record->moves_ntesuki.empty())
  {
    moves = record->moves_ntesuki;
  }
  else if (!record->moves_checkmate.empty())
  {
    moves = record->moves_checkmate;
  }
  else//both empty
  {
    //assert(((*record)[0]).isCheckmateSuccess() || verbose);
    return;
  }
  assert(!moves.empty() || verbose);

  for (unsigned int i = 0; i < moves.size(); ++i)
  {
    const HashKey child_hash_key = hash_key.newHashWithMove(moves[i]);
    if (show)
    {
      os << "\"" << hash_key
	 << "\" -> \"" << child_hash_key
	 << "\"\t[label=\"" << moves[i]
	 << "\"];\n";
    }

    const PdNtesukiRecord *child_record = table.find(child_hash_key, moves[i].to());
    if (!child_record) continue;

    if (((*child_record)[cur_ntesuki]).isCheckmateSuccess()
	|| verbose)
    {
      if (show)
      {
	print_node(child_hash_key, moves[i], cur_ntesuki, true);
      }
      attack(min_ntesuki, cur_ntesuki, child_hash_key, moves[i], depth_left - 1);
    }
  }//for each moves
}

/* =============================================================================
 * 外から呼び出される関数
 */
void osl::ntesuki::DumpPdNtesukiTable::
dump(int min_ntesuki, int depth,
     const HashKey hash_key, bool start_from_attack)
{
  os << "\n";
  const PdNtesukiRecord *record = table.find(hash_key, Position::STAND());
  unsigned int cur_ntesuki;
  for (cur_ntesuki = 0;
       cur_ntesuki <  PdNtesukiRecord::SIZE;
       ++cur_ntesuki)
  {
    if (((*record)[cur_ntesuki]).isCheckmateSuccess()) break;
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
  if (start_from_attack)
    attack(min_ntesuki, cur_ntesuki,
	   hash_key, Move::PASS(), depth);
  else
    defense(min_ntesuki, cur_ntesuki,
	    hash_key, Move::PASS(), depth);

  os << "}\n";
}
