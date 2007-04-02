/* checkMoveListProvider.h
 */
#ifndef _CHECKMOVELISTPROVIDER_H
#define _CHECKMOVELISTPROVIDER_H

#include "osl/checkmate/checkMove.h"
#include <ext/slist>

namespace osl
{
  namespace checkmate
  {
    class CheckMoveListProvider
    {
      typedef __gnu_cxx::slist<CheckMove*> list_t;
      list_t data;
      list_t::iterator cur;
      size_t index;
      static const size_t BucketSize = 2048*16;
    public:
      CheckMoveListProvider()
	: cur(data.begin()), index(BucketSize)
      {
      }
      ~CheckMoveListProvider()
      {
	clear();
      }
    private:
      void newBucket() 
      {
	data.push_front(new CheckMove[BucketSize]);
	cur = data.begin();
	index = 0;
      }
    public:
      CheckMove* alloc(size_t length) 
      {
	if (length == 0)
	  return 0;
	if (index + length > BucketSize)
	  newBucket();
	assert(cur != data.end());
	assert(index + length <= BucketSize);
	CheckMove *result = &(*cur)[index];
	index += length;
	return result;
      }
      void clear() 
      {
	while (! data.empty()) {
	  list_t::iterator p = data.begin();
	  delete [] *p;
	  data.pop_front();
	}
	index = BucketSize;
	cur = data.end();
      }
    };
  }
}


#endif /* _CHECKMOVELISTPROVIDER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
