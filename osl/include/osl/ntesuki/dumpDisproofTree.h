/* dumpDisproofTree.h
 */
#ifndef _NTESUKI_DUMP_DISPROOF_TREE_H
#define _NTESUKI_DUMP_DISPROOF_TREE_H
#include "pdNtesukiTable.h"
#include "osl/stl/hash_set.h"
#include <iostream>

namespace osl
{
  namespace ntesuki
  {
    class DumpDisproofTree
    {
      std::ostream& os;
      const PdNtesukiTable& table;
      
      hash_set<HashKey> visited_nodes, printed_nodes;
      unsigned int node_count[2];
      bool verbose;
    public:
      DumpDisproofTree(std::ostream& os,
		    PdNtesukiTable const& table,
		    bool verbose);
      ~DumpDisproofTree();
      
    private:
      bool
      check_update_visited(const HashKey& hash_key);

      static const char* colors[];
      
      void
      print_node(const HashKey& parent,
		 const HashKey& key,
		 const PdNtesukiRecord *record,
		 const NtesukiMove &last_move,
		 int cur_ntesuki,
		 bool is_attack);

      /**
       * 僎猾礎及用□玉及質咥
       */
      void
      attack (int min_ntesuki,
	      int cur_ntesuki,
	      const PdNtesukiRecord *record,
	      int depth_left);
      /**
       * 侂豢礎及用□玉及質咥
       */
      void
      defense(int min_ntesuki,
	      int cur_ntesuki,
	      const PdNtesukiRecord *record,
	      int depth_left);

    public:  
      void dump(int min_ntesuki,
		int depth,
		const HashKey hash_key,
		bool start_from_attack = true);
    };
  }
}

#endif /* _NTESUKI_DUMP_DISPROOF_TREE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
