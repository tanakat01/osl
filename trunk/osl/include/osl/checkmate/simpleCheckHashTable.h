/* simpleCheckHashTable.h
 */
#ifndef _SIMPLE_CHECK_HASHTABLE_H
#define _SIMPLE_CHECK_HASHTABLE_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkHashRecord.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  class HashKey;

  namespace checkmate
  {
    /**
     * 詰将棋用のテーブル
     * ArrayCheckHashTable と違って類似局面の利用はできない
     */
    class SimpleCheckHashTable
    {
      class Table;
      boost::scoped_ptr<Table> table;
      const Player attacker;
      CheckHashRecord rootNode;
    public:
      explicit SimpleCheckHashTable(Player attacker);
      ~SimpleCheckHashTable();

      CheckHashRecord *find(const HashKey& key);
      CheckHashRecord *allocate(const HashKey& key, const PathEncoding&);

      void clear();
      CheckHashRecord *root() { return &rootNode; }

      const CheckHashRecord *find(const HashKey& key) const;
      size_t size() const;
      Player getAttacker() const { return attacker; }
      void confirmNoVisitedRecords() const;
    };
    
  } // namespace checkmate
} // namespace osl

#endif /* _SIMPLE_CHECK_HASHTABLE_H_ */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
