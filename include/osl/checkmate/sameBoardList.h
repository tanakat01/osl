/* sameBoardList.h
 */
#ifndef _SAMEBOARDLIST_H
#define _SAMEBOARDLIST_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/pieceStand.h"
#include <ext/slist>


namespace osl
{
  namespace checkmate
  {
    typedef std::pair<PieceStand,CheckHashRecord> SameBoardElement;

    struct SameBoardList : public __gnu_cxx::slist<SameBoardElement>
    {
      CheckHashRecord *find(const PieceStand& blackStand)
      {
	for (iterator p=begin(); p!=end(); ++p)
	{
	  if (p->first == blackStand)
	    return &p->second;
	}
	return 0; 
      }
    };

  } // namespace checkmate
} // namespace osl

#endif /* _SAMEBOARDLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
