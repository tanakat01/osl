/* ptypePosition.h
 */
#ifndef _PTYPEPOSITION_H
#define _PTYPEPOSITION_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/carray.h"

namespace osl
{
  namespace category
  {
    struct PtypePositionTable
    {
      static const size_t indexMax = 32*256*256;
      static const CArray<short,indexMax> prob;
      static int getIndex(Move move)
      {
	PtypeO ptypeO=getPtypeO(move);
	Position from=getFrom(move);
	Position to=getTo(move);
	size_t index=(ptypeO-PTYPEO_MIN)*256*256
	  +static_cast<int>(from)*256+static_cast<int>(to);
	return index;
      }
      int operator[](int index) const { return prob[index]; }
    };

    /**
     * ptypeo, from, toに基づいた実現確率
     */
    struct PtypePosition : public TableProbabilityCategory
    {
      static const PtypePositionTable probTable;
      static const char *getName() { return "PtypePosition"; }
      static int minProb() 
      {
	// 本当は 0 とか 100 とか 134 とかあるけどとりあえず
	return 250;
      }
      static size_t getIndex(const CategoryEnv&, Move m)
      {
	return PtypePositionTable::getIndex(m);
      }
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& e, Move m, int pieceValue)
      {
	return std::make_pair(true, getIndex(e,m));
      }
      static int indexMax() { return PtypePositionTable::indexMax; }
      static bool isInCategory(const CategoryEnv&, Move) 
      {
	return true;
      }
    };
  } // namespace category
} // namespace osl

#endif /* _PTYPEPOSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
