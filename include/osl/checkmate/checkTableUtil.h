/* checkTableUtil.h
 */
#ifndef _CHECKTABLEUTIL_H
#define _CHECKTABLEUTIL_H

#include "osl/checkmate/checkHashRecord.h"
#include <cassert>
namespace osl
{
  class HashKey;
  namespace checkmate
  {
    struct CheckTableUtil
    {
      template <class Table>
      static
      void allocateRecord(CheckHashRecord*& record, Table& table, 
			  const HashKey& key, const PathEncoding& path,
			  CheckHashRecord *parent)
      {
	check_assert(record == 0);
	record = table.allocate(key, path);
	if (! record->parent)
	{
	  record->parent = parent;
	  record->distance = parent->distance+1;
	}
      }
    };

  } // namespace checkmate
} // namespace osl

#endif /* _CHECKTABLEUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
