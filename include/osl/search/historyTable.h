/* historyTable.h
 */
#ifndef OSL_SEARCH_HISTORYTABLE_H
#define OSL_SEARCH_HISTORYTABLE_H

#include "osl/state/numEffectState.h"
#include "osl/container/moveVector.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>

namespace osl
{
  namespace search
  {
    class HistoryTable
    {
      class Table;
      boost::scoped_ptr<Table> table;
    public:
      HistoryTable();
      ~HistoryTable();
      void clear();

      void setMove(int depth_left, Move best_move);
      void getMove(const NumEffectState& state, 
		   int depth_left, MoveVector& moves) const;
      /** @return 2000 if not found */
      int logp(Move) const;
      static int logp(double);
      void dump(std::ostream&) const;
    };
  } // namespace search
} // namespace osl

#endif /* OSL_SEARCH_HISTORYTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
