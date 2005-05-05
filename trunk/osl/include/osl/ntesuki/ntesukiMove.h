/* ntesukiMove.h
 */
#ifndef _NTESUKIMOVE_H
#define _NTESUKIMOVE_H

#include "osl/move.h"
#include "osl/ntesuki/ntesukiExceptions.h"

namespace osl
{
  namespace ntesuki
  {
    class PdNtesukiRecord;
    /**
     * Move に ntesuki 探索に関する情報を加えたもの
     *
     * - flag にノードの状態を保持するようにした
     */
    class NtesukiMove
    {
      enum Flags
      {
	NONE = 0,
	CHECK_FLAG = 1,			/** If this move is a check move. */
	PAWN_DROP_CHECKMATE_FLAG = 2,	/** If this move is a pawn drop checkmate foul. */
      };

      PdNtesukiRecord *record;
      osl::Move move;
      int flags;
      unsigned short h_proof, h_disproof;	// 4 byte
      
    public:
      NtesukiMove() : record(NULL), move(Move::INVALID()), flags(0) {};
      NtesukiMove(osl::Move m, Flags f) : move(m), flags(f), h_proof(1), h_disproof(1) {};
      NtesukiMove(osl::Move m) : move(m), flags(0), h_proof(1), h_disproof(1) {};

      /* static meathods */
      static NtesukiMove INVALID() { return NtesukiMove(Move::INVALID()); }

      /* about the state of the node */
      void setCheck()
      {
	ntesuki_assert(!(flags & CHECK_FLAG));
	flags |= CHECK_FLAG;
      };

      bool isCheck() const
      {
	return 	(flags & CHECK_FLAG) == CHECK_FLAG;
      }

      void setPawnDropCheckmate()
      {
	ntesuki_assert(!(flags & PAWN_DROP_CHECKMATE_FLAG));
	flags |= PAWN_DROP_CHECKMATE_FLAG;
      };

      bool isPawnDropCheckmate() const
      {
	return 	(flags & PAWN_DROP_CHECKMATE_FLAG) == PAWN_DROP_CHECKMATE_FLAG;
      }

      void setHEstimates(unsigned short p, unsigned short d)
      {
	h_proof = p;
	h_disproof = d;
      }

      unsigned short getProof() const
      {
	return h_proof;
      }
      unsigned short getDisproof() const
      {
	return h_disproof;
      }

      void setRecord(PdNtesukiRecord *r)
      {
	record = r;
      }

      PdNtesukiRecord *getRecord()
      {
	return record;
      }

      /* about the move */
      bool isValid() const { return move.isValid(); }
      bool isInvalid() const { return move.isInvalid(); }
      bool isNormal() const { return move.isNormal(); }
      bool isPass() const { return move.isPass(); }
      Position to() const { return move.to(); }
      Move getMove() const { return move; }

      /* for moves */
      bool operator==(const NtesukiMove& rhs) const
      {
	return move == rhs.move;
      };
      bool operator!=(const NtesukiMove& rhs) const
      {
	return move != rhs.move;
      };
    };

    std::ostream& operator<<(std::ostream& os, const NtesukiMove& move);
  }// ntesuki
}// osl
#endif /* _NTESUKIMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
