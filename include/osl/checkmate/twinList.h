/* twinList.h
 */
#ifndef _TWINLIST_H
#define _TWINLIST_H

#include "osl/checkmate/proofDisproof.h"
#include "osl/checkmate/checkMove.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/stl/slist.h"
#include "osl/pathEncoding.h"

namespace osl
{
  namespace checkmate
  {
    class CheckHashRecord;
    struct TwinEntry
    {
      PathEncoding path;
      // TODO: ポインタにするか Move と record だけにする
      CheckMove move;
      /**
       * 一番浅いloop先のアドレス，複数あれば0.
       * LoopDetection を NoCheckmate に切り替えるために使用
       */
      const CheckHashRecord *loopTo;
      TwinEntry(const PathEncoding& p, const CheckMove& m,
		const CheckHashRecord *l=0)
	: path(p), move(m), loopTo(l)
      {
      }
    };

    class TwinList : private slist<TwinEntry>
    {
    public:
      using slist<TwinEntry>::const_iterator;
      using slist<TwinEntry>::begin;
      using slist<TwinEntry>::end;
      using slist<TwinEntry>::empty;
      size_t size() const;
      void clear();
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
      const TwinEntry* findLoopTo(const CheckHashRecord *record) const
      {
	for (const_iterator p=begin(); p!=end(); ++p)
	{
	  if (p->loopTo == record)
	    return &*p;
	}
	return 0;
      }
      /** @param move 受方の場合のloopに導く手 */
      void addLoopDetection(const PathEncoding& path, const CheckMove& move,
			    const CheckHashRecord *loopTo)
      {
	check_assert(find(path) == end());
	push_front(TwinEntry(path, move, loopTo));
      }
    };
  }
}


#endif /* _TWINLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
