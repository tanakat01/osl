/* ptypePosition.h
 */
#ifndef _PTYPEPOSITION_H
#define _PTYPEPOSITION_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"

namespace osl
{
  namespace category
  {
    class PtypePositionTable
    {
      static const short prob[];
    public:
      template <class State>
      static int getProb(const State&, Move move)
      {
	PtypeO ptypeO=getPtypeO(move);
	Position from=getFrom(move);
	Position to=getTo(move);
	size_t index=(ptypeO-PTYPEO_MIN)*256*256
	  +static_cast<int>(from)*256+static_cast<int>(to);
	return static_cast<int>(prob[index]);
      }
    };

    /**
     * ptypeo, from, toに基づいた実現確率
     */
    struct PtypePosition
    {
      static const ProbabilityType probType = STANDARD;
      static const PtypePositionTable probTable;
      static const char *getName() { return "PtypePosition"; }
      static int minProb() 
      {
	// 本当は 0 とか 100 とか 134 とかあるけどとりあえず
	return 250;
      }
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
