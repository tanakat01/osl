/* twinList.h
 */
#ifndef _TWINLIST_H
#define _TWINLIST_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkMove.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/pathEncoding.h"
#include <ext/slist>

namespace osl
{
  namespace checkmate
  {
    struct TwinEntry
    {
      PathEncoding path;
      // TODO: ポインタにするか Move と record だけにする
      CheckMove move;
      TwinEntry(const PathEncoding& p, const CheckMove& m)
	: path(p), move(m)
      {
      }
    };

    class TwinList : public __gnu_cxx::slist<TwinEntry>
    {
    public:
      iterator find(const PathEncoding& path)
      {
	for (iterator p=begin(); p!=end(); ++p)
	{
	  if (p->path == path)
	    return p;
	}
	return end();
      }
      const_iterator find(const PathEncoding& path) const
      {
	for (const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->path == path)
	    return p;
	}
	return end();
      }
      /** @param move 受方の場合のloopに導く手 */
      void addLoopDetection(const PathEncoding& path, const CheckMove& move)
      {
	check_assert(find(path) == end());
	push_front(TwinEntry(path, move));
      }
    };
  }
}


#endif /* _TWINLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
