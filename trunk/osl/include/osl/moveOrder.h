/* moveOrder.h
 */
#ifndef _MOVEORDER_H
#define _MOVEORDER_H

#include "osl/move.h"
#include <algorithm>
namespace osl
{
  struct MoveOrder
  {
    /**
     * 取る手を前にもってくる
     */
    template <class Iterator>
    static void reorderCaptures(Iterator first, Iterator last)
    {
      while (first < --last)
      {
	while (true)
	{
	  if (first->capturePtype() == PTYPE_EMPTY)
	    break;
	  ++first;
	  if (! (first < last))
	    return;
	}
	assert(first->capturePtype() == PTYPE_EMPTY);
	while (true)
	{
	  if (! (first < last))
	    return;
	  if (last->capturePtype() != PTYPE_EMPTY)
	    break;
	  --last;
	}
	assert(last->capturePtype() != PTYPE_EMPTY);
	assert(first < last);
	std::swap(*first, *last);
	++first;
      }
    }
  };
} // namespace osl

#endif /* _MOVEORDER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
