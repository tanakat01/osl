/* dumpPdNtesukiTable.h
 */
#ifndef _NTESUKI_DUMP_PDNTESUKI_TABLE_H
#define _NTESUKI_DUMP_PDNTESUKI_TABLE_H
#include "pdNtesukiTable.h"
#include "osl/stl/hash_set.h"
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
    typedef std::pair<HashKey, Position> hash_pos;
  }

  namespace stl
  {
    template <typename T> struct hash;
    template <>
    struct hash<ntesuki::hash_pos>
    {
      unsigned long operator()(const ntesuki::hash_pos& hs) const{
	return hs.first.getSignature() + hs.second.uintValue();
      }
    };
  }

  namespace ntesuki
  {
    class DumpPdNtesukiTable
    {
      std::ostream& os;
      const PdNtesukiTable& table;
      
      hash_set<hash_pos> visited_nodes, printed_nodes;

      bool verbose;
      int LARGE_PDP_NUM;
    public:
      DumpPdNtesukiTable(std::ostream& os, PdNtesukiTable const& table,
			 bool verbose, int lpn = 500)
	: os(os), table(table), verbose(verbose), LARGE_PDP_NUM(lpn)
      {
      }
      
      ~DumpPdNtesukiTable()
      {
      }

    private:
      /**
       * 攻撃側のノードの処理
       */

      bool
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

      void
      print_attack_node(const HashKey& hash_key,
			const Move &last_move,
			int cur_ntesuki)
      {
	if (printed_nodes.find(hash_pos(hash_key, last_move.to())) != visited_nodes.end())
	{
	  return;
	}
	printed_nodes.insert(hash_pos(hash_key, last_move.to()));

	const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
	assert(record);
	assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);

	int proof = (*record)[cur_ntesuki].proof();
	int disproof = (*record)[cur_ntesuki].disproof();

	os << "\"" <<hash_key;
	if (4 == cur_ntesuki)
	  os << "\"\t[label=\"(A, "
	     << proof << ", " << disproof
	     <<")\", color=\"blue";
	else
	  os << "\"\t[label=\"(A, "
	     << proof << ", " << disproof
	     <<")\", color=\"lightblue"  << cur_ntesuki + 1;;
	os << "\"];\n";
      }

      void
      print_defense_node(const HashKey& hash_key,
			 const Move& last_move,
			 int cur_ntesuki)
      {
	if (printed_nodes.find(hash_pos(hash_key, last_move.to())) != visited_nodes.end())
	{
	  return;
	}
	printed_nodes.insert(hash_pos(hash_key, last_move.to()));

	const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
	assert(record);
	assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);

	int proof = (*record)[cur_ntesuki].proof();
	int disproof = (*record)[cur_ntesuki].disproof();

	{
	  os << "\"" <<hash_key;
	  if (4 == cur_ntesuki)
	    os << "\"\t[label=\"(D, "
	       << proof << ", " << disproof
	       << ")\", color=\"red";
	  else
	    os << "\"\t[label=\"(D"
	       << proof << ", " << disproof
	       << ")\", color=\"lightpink" << cur_ntesuki + 1;
	  os << "\"];\n";
	}
      }

      void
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

	if ((proof == 0 || disproof ==0) && verbose) return;
	if ((proof < LARGE_PDP_NUM && disproof < LARGE_PDP_NUM)
	    && verbose)
	{
	  show = false;
	}

	if (show) print_attack_node(hash_key, last_move, cur_ntesuki);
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
	  for (;!((*record)[child_ntesuki]).isCheckmateSuccess() &&
		 child_ntesuki < cur_ntesuki;
	       ++child_ntesuki)
	  {
	  }

	  if (((*record_child)[child_ntesuki]).isCheckmateSuccess())
	  {
	    if (show)
	    {
	      os << "\"" << hash_key
		 << "\" -> \"" << child_hash_key
		 << "\"\t [label=\"" << moves[i]
		 << "\"];\n";
	      print_defense_node(child_hash_key, moves[i], cur_ntesuki);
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
	      print_defense_node(child_hash_key, moves[i], cur_ntesuki);
	    }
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
	bool show = true;

	assert (cur_ntesuki >= 0);
	if (check_update_visited(hash_key, last_move)) return;

	const PdNtesukiRecord *record = table.find(hash_key, last_move.to());
	assert(record);
	assert(((*record)[cur_ntesuki]).isCheckmateSuccess() || verbose);


	int proof = (*record)[cur_ntesuki].proof();
	int disproof = (*record)[cur_ntesuki].disproof();

	if ((proof == 0 || disproof ==0) && verbose) return;
	if ((proof < LARGE_PDP_NUM && disproof < LARGE_PDP_NUM)
	    && verbose)
	{
	  show = false;
	}

	if (show) print_defense_node(hash_key, last_move, cur_ntesuki);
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
	      print_attack_node(pass_hash_key, Move::PASS(), cur_ntesuki - 1);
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
	      print_attack_node(child_hash_key, moves[i], cur_ntesuki);
	    }
	    attack(min_ntesuki, cur_ntesuki, child_hash_key, moves[i], depth_left - 1);
	  }
	}//for each moves
      }
    public:  
      void dump(int min_ntesuki, int depth,
		const HashKey hash_key, bool start_from_attack = true)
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
    };
  }
}

#endif /* _NTESUKI_DUMP_PDNTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
