/* dominanceTable.h
 */
#ifndef _DOMINANCE_TABLE_H
#define _DOMINANCE_TABLE_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkHashRecord.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  class HashKey;

  namespace checkmate
  {
    /**
     * 詰将棋用のテーブル.
     * ArrayCheckHashTable の簡易版
     */
    class DominanceTable
    {
      class Table;
      boost::scoped_ptr<Table> table;
      const Player attacker;
      CheckHashRecord rootNode;
    public:
      explicit DominanceTable(Player attacker);
      ~DominanceTable();

      CheckHashRecord *find(const HashKey& key);
      CheckHashRecord *allocate(const HashKey& key);

      void clear();
      CheckHashRecord *root() { return &rootNode; }

      const CheckHashRecord *find(const HashKey& key) const;
      size_t size() const;
      Player getAttacker() const { return attacker; }
      void confirmNoVisitedRecords() const;
    };
    
  } // namespace checkmate
} // namespace osl

#endif /* _DOMINANCE_TABLE_H_ */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
