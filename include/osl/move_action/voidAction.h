#ifndef _VOID_ACTION_H
#define _VOID_ACTION_H

#include "osl/piece.h"
namespace osl
{
  namespace move_action
  {
    /**
     * なにもしない.
     * 主にデバッグ用
     */
    class VoidAction {
    public:
      void simpleMove(Position, Position, Ptype, bool, Player,Move){
      }
      void unknownMove(Position, Position, Piece, Ptype, bool, Player,Move){
      }
      void dropMove(Position, Ptype, Player,Move){
      }
      void simpleMove(Position, Position, Ptype, bool, Player){
      }
      void unknownMove(Position, Position, Piece, Ptype, bool, Player){
      }
      void dropMove(Position, Ptype, Player){
      }
    };
  } // namespace move_action
} // namespace osl
#endif // _VOID_ACTION_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
