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
	ATTACK_BACK_FLAG = 4,		/** If this move is an attack back. */
	IMMEDIATE_CHECKMATE = 8,	/** If this move is an immidiate checkmate. */
	//16, 32, 64, 128 not used
	WHITE_SHIFT = 4,
	IS_SUCCESS_SHIFT = 16,		/** This move leads to checkmate success. */
	IS_SUCCESS_BLACK_SHIFT = IS_SUCCESS_SHIFT,
	IS_SUCCESS_WHITE_SHIFT = IS_SUCCESS_SHIFT + WHITE_SHIFT,
	IS_SUCCESS_BLACK_BASE = 1 << IS_SUCCESS_BLACK_SHIFT,
	IS_SUCCESS_WHITE_BASE = 1 << IS_SUCCESS_WHITE_SHIFT,
	IS_SUCCESS_BLACK_MASK = 0xf * IS_SUCCESS_BLACK_BASE,
	IS_SUCCESS_WHITE_MASK = 0xf * IS_SUCCESS_WHITE_BASE,
	IS_FAIL_SHIFT = 24,		/** This move leads to checkmate fail. */
	IS_FAIL_BLACK_SHIFT = IS_FAIL_SHIFT,
	IS_FAIL_WHITE_SHIFT = IS_FAIL_SHIFT + WHITE_SHIFT,
	IS_FAIL_BLACK_BASE = 1 << IS_FAIL_SHIFT,
	IS_FAIL_WHITE_BASE = 1 << (IS_FAIL_SHIFT + WHITE_SHIFT),
	IS_FAIL_BLACK_MASK = 0xf * IS_FAIL_BLACK_BASE,
	IS_FAIL_WHITE_MASK = 0xf * IS_FAIL_WHITE_BASE,
      };

      template <Player P>
      int is_success_flag(int pass_left) const
      {
	ntesuki_assert(pass_left >= 0 && 
		       pass_left <= 3);
	if (P == BLACK)
	  return 1 << (IS_SUCCESS_BLACK_SHIFT + pass_left);
	if (P == WHITE)
	  return 1 << (IS_SUCCESS_WHITE_SHIFT + pass_left);
      }

      template <Player P>
      int is_fail_flag(int pass_left) const
      {
	ntesuki_assert(pass_left >= 0 && 
		       pass_left <= 3);
	if (P == BLACK)
	  return 1 << (IS_FAIL_BLACK_SHIFT + pass_left);
	else
	  return 1 << (IS_FAIL_WHITE_SHIFT + pass_left);
      }

      PdNtesukiRecord *record;
      osl::Move move;
      int flags;
      unsigned short h_proof, h_disproof;	// 4 byte
      
    public:
      NtesukiMove() : record(NULL), move(Move::INVALID()), flags(0) {};
      NtesukiMove(osl::Move m) : record(NULL), move(m), flags(0), h_proof(1), h_disproof(1) {};
      NtesukiMove(osl::Move m, Flags f) : record(NULL), move(m), flags(f), h_proof(1), h_disproof(1) {};

      /* static methods */
      static NtesukiMove INVALID() { return NtesukiMove(Move::INVALID()); }
      static NtesukiMove ATTACK_BACK() { return NtesukiMove(Move::INVALID(), ATTACK_BACK_FLAG); }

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

      template<Player P>
      void setImmediateCheckmate()
      {
	if (P == BLACK)
	  flags |= (IS_SUCCESS_BLACK_MASK | IMMEDIATE_CHECKMATE);
	else
	  flags |= (IS_SUCCESS_WHITE_MASK | IMMEDIATE_CHECKMATE);
      };

      bool isImmediateCheckmate()const
      {
	return flags & IMMEDIATE_CHECKMATE;
      };

      template<Player P>
      void setCheckmateSuccess(int pass_left)
      {
	ntesuki_assert(!(flags & is_success_flag<P>(pass_left)));
	ntesuki_assert(!(flags & is_fail_flag<P>(pass_left)));
	flags |= is_success_flag<P>(pass_left);
      };

      template<Player P>
      bool isCheckmateSuccess(int pass_left) const
      {
	return 	(flags & is_success_flag<P>(pass_left)) == is_success_flag<P>(pass_left);
      }

      bool isCheckmateSuccessSlow(Player P, int pass_left) const
      {
	if (P == BLACK)
	  return isCheckmateSuccess<BLACK>(pass_left);
	else
	  return isCheckmateSuccess<WHITE>(pass_left);
      }

      template<Player P>
      void setCheckmateFail(int pass_left)
      {
	ntesuki_assert(!(flags & is_fail_flag<P>(pass_left)));
	ntesuki_assert(!(flags & is_success_flag<P>(pass_left)));
	flags |= is_fail_flag<P>(pass_left);
      };

      template<Player P>
      bool isCheckmateFail(int pass_left) const
      {
	return 	(flags & is_fail_flag<P>(pass_left)) == is_fail_flag<P>(pass_left);
      }

      bool isCheckmateFailSlow(Player P, int pass_left) const
      {
	if (P == BLACK)
	  return isCheckmateFail<BLACK>(pass_left);
	else
	  return isCheckmateFail<WHITE>(pass_left);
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

      bool isAttackBack() const
      {
	return 	(flags & ATTACK_BACK_FLAG) == ATTACK_BACK_FLAG;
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

      const PdNtesukiRecord *getRecord() const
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
      friend std::ostream& operator<<(std::ostream& os, const NtesukiMove& move);
    };

  }// ntesuki
}// osl
#endif /* _NTESUKIMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
