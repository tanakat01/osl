/* applyMoveWithPath.h
 */
#ifndef _APPLYMOVEWITHPATH_H
#define _APPLYMOVEWITHPATH_H

#include "osl/applyMove.h"
#include "osl/pathEncoding.h"
namespace osl
{
  template<Player P>
  struct ApplyMoveWithPath
  {
    /**
     * doUndoMove の PathEncoding をメンテナンスするバージョン
     */
    template <class State, class Helper>
    static 
    void doUndoMove(State& state, PathEncoding& path, Move move, Helper& h)
    {
      PathEncoding oldPath = path;
      path.pushMove(move);
      ApplyMove<P>::doUndoMove(state,move,h);
      path = oldPath;
    }
  };
}


#endif /* _APPLYMOVEWITHPATH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
