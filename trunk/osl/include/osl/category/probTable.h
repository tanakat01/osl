/* probTable.h
 */
#ifndef _PROBTABLE_H
#define _PROBTABLE_H

#include "osl/carray.h"
namespace osl
{
  namespace category
  {
    struct ProbTable
    {
      /**
       * -2750以上32ごとのprobを与える。
       */
      const CArray<int,172> prob32;
      int getProb(int diff) const
      {
	if (diff<-2750) 
	  return 1000;
	else if (diff>=2750) 
	  return 19;
	else
	{
	  const size_t index=(diff+2750)>>5;
	  return prob32[index];
	}
      }
    };
  } // namespace category
} // osl


#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
