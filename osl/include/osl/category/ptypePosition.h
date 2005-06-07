/* ptypePosition.h
 */
#ifndef _PTYPEPOSITION_H
#define _PTYPEPOSITION_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/misc/carray.h"

namespace osl
{
  namespace category
  {
    struct PtypePositionTable : public ProbTable<32*256*256>
    {
      typedef ProbTable<32*256*256> base_t;
      PtypePositionTable(const char *h, const char *n)
	: base_t(h,n)
      {
      }
      static int getIndex(Move move)
      {
	PtypeO ptypeO=move.ptypeO();
	Position from=move.from();
	Position to=move.to();
	size_t index=(ptypeO-PTYPEO_MIN)*256*256+from.index()*256+to.index();
	return index;
      }
    };

    /**
     * ptypeo, from, toに基づいた実現確率
     */
    struct PtypePosition : public TableProbabilityCategory
    {
      static Interpolator<PtypePositionTable> probTable;
      static const char *getName() { return "PtypePosition"; }
      static const bool FirstMatchOnly = true;
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& env, Move m, int piece_value)
      {
	if ((! env.quiet) || (piece_value != 0))
	  return std::make_pair(false,0u);
	return std::make_pair(true, PtypePositionTable::getIndex(m));
      }
    };
  } // namespace category
} // namespace osl

#endif /* _PTYPEPOSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
