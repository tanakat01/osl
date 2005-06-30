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
#if 0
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
#endif

  namespace ntesuki
  {
    class DumpPdNtesukiTable
    {
      std::ostream& os;
      const PdNtesukiTable& table;
      
      hash_set<HashKey> visited_nodes, printed_nodes;

      bool verbose;
      unsigned int large_proof_num;
    public:
      DumpPdNtesukiTable(std::ostream& os, PdNtesukiTable const& table,
			 bool verbose, int lpn = 500);
      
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
       * 攻撃側のノードの処理
       */
      void
      attack (int min_ntesuki,
	      int cur_ntesuki,
	      const HashKey& hash_key,
	      const PdNtesukiRecord *record,
	      const NtesukiMove& last_move,
	      int depth_left);
      /**
       * 防御側のノードの処理
       */
      void
      defense(int min_ntesuki,
	      int cur_ntesuki,
	      const HashKey& hash_key,
	      const PdNtesukiRecord *record,
	      const NtesukiMove& last_move,
	      int depth_left);

    public:  
      void dump(int min_ntesuki, int depth,
		const HashKey hash_key, bool start_from_attack = true);
    };
  }
}

#endif /* _NTESUKI_DUMP_PDNTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
