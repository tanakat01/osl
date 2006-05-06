/* tableStack.h
 */
#ifndef OSL_TABLESTACK_H
#define OSL_TABLESTACK_H

#include "osl/hash/hashKey.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace search
  {
    class SimpleHashTable;
  } // namespace search
  using search::SimpleHashTable;
  namespace game_playing
  {
    /**
     * SimpleHashTable を一定サイズまで保持. 指手間で局面表の再利用を支援.
     */
    class TableStack
    {
    public:
      static const size_t max_size = 2;
      static const int migration_depth = 16;
      static const int migration_limit = 200;
    private:
      class TableWithRoot;
      class Stack;
      boost::scoped_ptr<Stack> stack;
    public:
      TableStack();
      TableStack(const TableStack&);
      ~TableStack();
      /** 自分が指した */
      void pushMove(Move selected, const HashKey& root, const SimpleHashTable&);
      /** 相手が指した */
      void pushMove(Move);
      void popMove();
      void clear();

      void migrate(SimpleHashTable&) const;
    };
  } // game_playing
} // osl

#endif /* OSL_TABLESTACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
