/* getPiece.h
 */
#ifndef _GETPIECE_H
#define _GETPIECE_H

#include "osl/piece.h"
namespace osl
{
  namespace effect_action
  {
    /**
     * 利きを持つ駒を調べる
     */
    template<class State>
    struct GetPiece
    {
      Piece& piece;
      GetPiece(Piece& piece) :piece(piece){}
      bool done() const { return true; }
      template<Player P>
      void doAction(Piece p,Position pos){ piece=p; }
    };
  } // namespace effect_action
} // namespace osl


#endif /* _GETPIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
