/* dumpPdNtesukiTable.h
 */
#ifndef _NTESUKI_DUMP_PDNTESUKI_TABLE_H
#define _NTESUKI_DUMP_PDNTESUKI_TABLE_H
#include "pdNtesukiTable.h"
#include <iostream>
/*
 * Table の中身を出力するための関数
 *
 *  本来はここらあたりは一つのテンプレートクラスにまとめた上で、
 *  テンプレート引数で table_t や state_t を渡せるようにするべき
 */

namespace osl
{
  namespace ntesuki
  {
    class DumpPdNtesukiTable
    {
      std::ostream& os;
      PdNtesukiTable const& table;
      bool verbose;
    public:
      DumpPdNtesukiTable(std::ostream& os, PdNtesukiTable const& table, bool verbose)
	: os(os), table(table), verbose(verbose)
      {
      }
      
      ~DumpPdNtesukiTable()
      {
      }

    private:
      /**
       * 攻撃側のノードの処理
       */
      void
      attack (int min_ntesuki,
	      int cur_ntesuki,
	      const HashKey hash_key,
	      const Move last_move,
	      int depth_left)
      {
	assert (cur_ntesuki >= 0); 

	os << "\"" <<hash_key;
	if (4 == cur_ntesuki)
	  os << "\"\t[label=\"A\", color=\"blue";
	else
	  os << "\"\t[label=\"A\", color=\"lightblue" << cur_ntesuki + 1;
	os << "\"];\n";

	if (0 == depth_left) return;
	
	const PdNtesukiRecord *record = table.find(hash_key);
	assert(record);
	assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);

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
	    table.find(child_hash_key);
	  
	  if (!record_child) continue;
	  if (((*record_child)[0]).isPawnDropFoul(moves[i])) continue;
	  
	  int child_ntesuki = 0;
	  for (;!((*record)[child_ntesuki]).isCheckmateSuccess() &&
		 child_ntesuki < cur_ntesuki;
	       ++child_ntesuki)
	  {
	  }

	  if (((*record_child)[child_ntesuki]).isCheckmateSuccess())
	  {
	    os << "\"" << hash_key
	       << "\" -> \"" << child_hash_key
	       << "\"\t [label=\"" << moves[i]
	       << "\"];\n";

	    defense (min_ntesuki, child_ntesuki, child_hash_key,
		     moves[i], depth_left - 1);
	  }
	  else if (verbose)
	  {
	    os << "\"" << hash_key
	       << "\" -> \"" << child_hash_key
	       << "\"\t [label=\"" << moves[i]
	       << "\", color=deepskyblue];\n";
	    
	    defense (min_ntesuki, child_ntesuki, child_hash_key,
		     moves[i], depth_left - 1);
	  }
	}//for each move
	assert(verbose);
      }
      
      /**
       * 防御側のノードの処理
       */
      void
      defense(int min_ntesuki,
	      int cur_ntesuki,
	      const HashKey hash_key,
	      const Move last_move,
	      int depth_left)
      {
	assert (cur_ntesuki >= 0);
	os << "\"" <<hash_key;
	if (4 == cur_ntesuki)
	  os << "\"\t[label=\"D\", color=\"red";
	else
	  os << "\"\t[label=\"D\", color=\"lightpink" << cur_ntesuki + 1;
	os << "\"];\n";

	if (0 == depth_left) return;

	const PdNtesukiRecord *record = table.find(hash_key);
	assert(record);
	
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
	  assert(((*record)[0]).isCheckmateSuccess() || verbose);
	  return;
	}
	assert(!moves.empty() || verbose);

	for (unsigned int i = 0; i < moves.size(); ++i)
	{
	  const HashKey child_hash_key = hash_key.newHashWithMove(moves[i]);
	  const PdNtesukiRecord *child_record = table.find(child_hash_key);
	  if (!child_record) continue;

	  if (((*child_record)[cur_ntesuki]).isCheckmateSuccess())
	  {
	    os << "\"" << hash_key
	       << "\" -> \"" << child_hash_key
	       << "\"\t[label=\"" << moves[i]
	       << "\"];\n";
	    attack(min_ntesuki, cur_ntesuki, child_hash_key, moves[i], depth_left - 1);
	  }
	  else if (verbose)
	  {
	    os << "\"" << hash_key
	       << "\" -> \"" << child_hash_key
	       << "\"\t [label=\"" << moves[i]
	       << "\", color=deepskyblue];\n";
	    
	    attack(min_ntesuki, cur_ntesuki, child_hash_key, moves[i], depth_left - 1);
	  }
	}//for each moves

	//pass
	if (0 == cur_ntesuki || cur_ntesuki == min_ntesuki)
	{
	  return;
	}
	const HashKey pass_hash_key = hash_key.newHashWithMove(Move::PASS());
	const PdNtesukiRecord *record_pass = table.find(pass_hash_key);
	if(!record_pass)
	{
	  assert(verbose);
	  return;
	}

	os << "\"" << hash_key
	   << "\" -> \"" << pass_hash_key
	   << "\"\t[color=gray, label=\"PASS\"];\n";
	attack(min_ntesuki, cur_ntesuki - 1, pass_hash_key, Move::PASS(), depth_left - 1);
      }
    public:  
      void dump (int min_ntesuki, int depth, const HashKey hash_key)
      {
	os << "\n";
	const PdNtesukiRecord *record = table.find(hash_key);
	int cur_ntesuki = 0;
	for (;cur_ntesuki <  PdNtesukiRecord::SIZE - 1;
	     ++cur_ntesuki)
	{
	  if (((*record)[cur_ntesuki]).isCheckmateSuccess()) break;
	}
	os << "digraph ntesuki {\n"
	   << "	  node [color=lightblue2, style=filled];\n";
	attack(min_ntesuki, cur_ntesuki,
	       hash_key, Move::PASS(), depth);
	os << "}\n";
      }
    };
  }
}

#endif /* _NTESUKI_DUMP_PDNTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
