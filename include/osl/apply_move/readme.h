/* readme.h
 */
#ifndef _README_H
#define _README_H

namespace osl
{
  /**
   * stateに対して，指手を指したり(doMove)，指して何かしたあと戻したり(doUndo)
   * するための仕掛け．
   *
   * 速度重視:
   * - ApplyMove
   * 実装時間重視:
   * - ApplyMoveOfTurn
   * - DoUndoMoveLock
   * など.
   */
  namespace apply_move
  {
  }
}
#endif /* _README_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
