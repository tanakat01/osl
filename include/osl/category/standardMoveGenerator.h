/* standardMoveGenerator.h
 */
#ifndef _STANDARD_MOVE_GENERATOR_H
#define _STANDARD_MOVE_GENERATOR_H

#include "osl/categoryList.h"
#include "osl/kingEscapeMoves.h"
#include "osl/captureCheckMoveGen.h"
#include "osl/captureEscapeMoveGen.h"
#include "osl/otherMoveGen.h"

namespace osl
{
  /**
   * 確率探索で使う MoveGenerator
   * 確率を測った時と同じ順番である必要があることに注意
   *
   * 現在はリストの最後は null でなくて良いという仕様
   */
  typedef CategoryList
  <CaptureCheckMoveGenerator, CategoryList
   <KingEscapeMoves, CategoryList
    <CaptureEscapeMoveGenerator, OtherMoveGenerator > > >
  StandardMoveGenerator;
}

#endif /* _STANDARD_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
