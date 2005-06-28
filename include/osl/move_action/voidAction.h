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
      void simpleMove(Position from,Position to,Ptype ptype, bool isPromote,Player p){
      }
      void unknownMove(Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
      }
      void dropMove(Position to,Ptype ptype,Player p){
      }
    };
  } // namespace move_action
} // namespace osl
#endif // _VOID_ACTION_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
