/* twinEntry.h
 */
#ifndef _TWINENTRY_H
#define _TWINENTRY_H

#include "osl/checkmate/checkMove.h"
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

  } // namespace checkmate
} // namespace osl


#endif /* _TWINENTRY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
