/* moveOrder.h
 */
#ifndef _MOVEORDER_H
#define _MOVEORDER_H

#include "osl/move.h"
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
	  if (getCapturePtype(*first) == PTYPE_EMPTY)
	    break;
	  ++first;
	  if (! (first < last))
	    return;
	}
	assert(getCapturePtype(*first) == PTYPE_EMPTY);
	while (true)
	{
	  if (! (first < last))
	    return;
	  if (getCapturePtype(*last) != PTYPE_EMPTY)
	    break;
	  --last;
	}
	assert(getCapturePtype(*last) != PTYPE_EMPTY);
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
