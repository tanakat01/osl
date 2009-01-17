/* simpleState.tcc
 */
#ifndef _SIMPLE_STATE_TCC
#define _SIMPLE_STATE_TCC

#include "osl/state/simpleState.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/doUndoMoveLock.tcc"

namespace osl
{
  namespace apply_move
  {
  template <>
  class DoUndoMoveLockSimple<SimpleState> : public DoUndoMoveLockCleanUp
  {
    SimpleState& state;
    Position from, to;
    Piece oldPiece;
    int num;
    bool clearPawn;
  public:
    DoUndoMoveLockSimple(SimpleState& s, 
			 Position f, Position t, int promoteMask);
    ~DoUndoMoveLockSimple();
  };

  template <>
  class DoUndoMoveLockDrop<SimpleState> : public DoUndoMoveLockCleanUp
  {
    SimpleState& state;
    Position to;
    Ptype ptype;
    Piece oldPiece;
    int num, numIndex, numLow;
    bool pawnDrop;
  public:
    DoUndoMoveLockDrop(SimpleState& state, 
		       Position to, Ptype ptype);
    ~DoUndoMoveLockDrop();
  };
  
  template <>
  class DoUndoMoveLockCapture<SimpleState> : public DoUndoMoveLockCleanUp
  {
    SimpleState& state;
    Position from, to;
    Piece target;
    Piece oldPiece;
    int num0, num1;
    int num1Index;
    mask_t num1Mask;
    Ptype capturePtype;
    bool pawnPromotion, pawnCapture;
  public:
    DoUndoMoveLockCapture(SimpleState& state, 
			  Position from, Position to, Piece target,
			  int promoteMask);
    ~DoUndoMoveLockCapture();
  };  
  }
}

#endif /* _SIMPLE_STATE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
