/* checkMultiple.h
 */
#ifndef _CHECKMULTIPLE_H
#define _CHECKMULTIPLE_H

#include "osl/piece.h"
namespace osl
{
  namespace effect_action
  {
    /**
     * 複数の利きを持つかどうかをチェックする
     */
    template<class State>
    struct CheckMultiple
    {
      Piece& piece;
      int count;
      CheckMultiple(Piece& piece) :piece(piece),count(0){}
      bool done() const { return count>=2; }
      template<Player P>
      void doAction(Piece p,Position pos){ piece=p; count++; }
    };

  } // namespace effect_action
} // namespace osl


#endif /* _CHECKMULTIPLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:


