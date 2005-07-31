/* ntesukiMove.cc
 */
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMove.tcc"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include <iostream>


/* Constructors and destructors
 */
osl::ntesuki::NtesukiMove::
NtesukiMove()
  : record(NULL), move(Move::INVALID()), flags(0) {};

osl::ntesuki::NtesukiMove::
NtesukiMove(osl::Move m)
  : record(NULL), move(m), flags(0),
    h_proof(1), h_disproof(1),
    threatmate_prob(-1.0)
{};

osl::ntesuki::NtesukiMove::
NtesukiMove(osl::Move m, Flags f)
  : record(NULL), move(m), flags(f),
    h_proof(1), h_disproof(1),
    threatmate_prob(-1.0)
{};

osl::ntesuki::NtesukiMove::
NtesukiMove(const NtesukiMove& m)
  : record(NULL), move(m.move), flags(m.flags),
    h_proof(m.h_proof), h_disproof(m.h_disproof),
    threatmate_prob(m.threatmate_prob)
{
  if (m.record) setRecord(m.record);
};

osl::ntesuki::NtesukiMove
osl::ntesuki::NtesukiMove::
operator=(const NtesukiMove& m)
{
  if (this == &m) return *this;

  move = m.move;
  flags = m.flags;
  h_proof = m.h_proof;
  h_disproof = m.h_disproof;
  threatmate_prob = m.threatmate_prob;

  record = NULL;
  if (m.record) setRecord(m.record);

  return *this;
};

osl::ntesuki::NtesukiMove::
~NtesukiMove()
{
  clearRecord();
}

/* static methods */
osl::ntesuki::NtesukiMove osl::ntesuki::NtesukiMove::
INVALID() { return NtesukiMove(Move::INVALID()); }
osl::ntesuki::NtesukiMove osl::ntesuki::NtesukiMove::
ATTACK_BACK() { return NtesukiMove(Move::INVALID(), ATTACK_BACK_FLAG); }


/* about the state of the node */
void osl::ntesuki::NtesukiMove::
setCheck()
{
  ntesuki_assert(!(flags & CHECK_FLAG));
  flags |= CHECK_FLAG;
};

bool osl::ntesuki::NtesukiMove::
isCheck() const
{
  return 	(flags & CHECK_FLAG) == CHECK_FLAG;
}

void osl::ntesuki::NtesukiMove::
setInterpose()
{
  ntesuki_assert(!(flags & INTERPOSE));
  flags |= INTERPOSE;
};

bool osl::ntesuki::NtesukiMove::
isInterpose() const
{
  return 	(flags & INTERPOSE) == INTERPOSE;
}

void osl::ntesuki::NtesukiMove::
setNoPromote()
{
  ntesuki_assert(!(flags & NOPROMOTE));
  flags |= NOPROMOTE;
};

bool osl::ntesuki::NtesukiMove::
isNoPromote() const
{
  return 	(flags & NOPROMOTE) == NOPROMOTE;
}


void osl::ntesuki::NtesukiMove::
setToOld()
{
  flags |= TO_OLDER_CHILD;
};

bool osl::ntesuki::NtesukiMove::
isToOld() const
{
  return 	(flags & TO_OLDER_CHILD) == TO_OLDER_CHILD;
}

bool osl::ntesuki::NtesukiMove::
isImmediateCheckmate()const
{
  return flags & IMMEDIATE_CHECKMATE;
};


/* estimates
 */
void osl::ntesuki::NtesukiMove::
setPawnDropCheckmate()
{
  ntesuki_assert(!(flags & PAWN_DROP_CHECKMATE_FLAG));
  flags |= PAWN_DROP_CHECKMATE_FLAG;
};

bool osl::ntesuki::NtesukiMove::
isPawnDropCheckmate() const
{
  return 	(flags & PAWN_DROP_CHECKMATE_FLAG) == PAWN_DROP_CHECKMATE_FLAG;
}

bool osl::ntesuki::NtesukiMove::
isAttackBack() const
{
  return 	(flags & ATTACK_BACK_FLAG) == ATTACK_BACK_FLAG;
}

void osl::ntesuki::NtesukiMove::
setHEstimates(unsigned short p, unsigned short d)
{
  h_proof = p;
  h_disproof = d;
}

void osl::ntesuki::NtesukiMove::
setThreatmateProb(double p)
{
  threatmate_prob = p;
}

unsigned short osl::ntesuki::NtesukiMove::
getProof(int i, int p) const
{
  return h_proof;
}

unsigned short osl::ntesuki::NtesukiMove::
getDisproof(int i, int d) const
{
  return h_disproof;
}

bool osl::ntesuki::NtesukiMove::
isCheckmateSuccessSlow(Player P, int pass_left) const
{
  if (P == BLACK)
    return isCheckmateSuccess<BLACK>(pass_left);
  else
    return isCheckmateSuccess<WHITE>(pass_left);
}

bool osl::ntesuki::NtesukiMove::
isCheckmateFailSlow(Player P, int pass_left) const
{
  if (P == BLACK)
    return isCheckmateFail<BLACK>(pass_left);
  else
    return isCheckmateFail<WHITE>(pass_left);
}

/* about the node after the move
 */
void osl::ntesuki::NtesukiMove::
setRecord(PdNtesukiRecord *r)
{
  ntesuki_assert(r);
  if (record)
  {
    if (record == r)
    {
      return;
    }
    clearRecord();
  }

  record = r;
}

osl::ntesuki::PdNtesukiRecord*
osl::ntesuki::NtesukiMove::
getRecord()
{
  return record;
}

const osl::ntesuki::PdNtesukiRecord*
osl::ntesuki::NtesukiMove::
getRecord() const
{
  return record;
}

/* about the node after the move
 */
void osl::ntesuki::NtesukiMove::
clearRecord()
{
  if (record)
  {
    record = NULL;
  }
}

/* about the move */
bool osl::ntesuki::NtesukiMove::
isValid() const { return move.isValid(); }
bool osl::ntesuki::NtesukiMove::
isInvalid() const { return move.isInvalid(); }
bool osl::ntesuki::NtesukiMove::
isNormal() const { return move.isNormal(); }
bool osl::ntesuki::NtesukiMove::
isPass() const { return move.isPass(); }
osl::Position osl::ntesuki::NtesukiMove::
to() const { return move.to(); }
osl::Move osl::ntesuki::NtesukiMove::
getMove() const { return move; }

/* for moves */
bool osl::ntesuki::NtesukiMove::
operator==(const NtesukiMove& rhs) const
{
  return move == rhs.move;
};
bool osl::ntesuki::NtesukiMove::
operator!=(const NtesukiMove& rhs) const
{
  return move != rhs.move;
};
/* output to stream
 */
std::ostream& osl::ntesuki::
operator<<(std::ostream& os, const osl::ntesuki::NtesukiMove& move)
{
  return os << move.getMove() << "(" << move.isCheck() << "," << move.flags << ")";
}

namespace osl
{
  namespace ntesuki
  {
    template void NtesukiMove::setCheckmateSuccess<BLACK>(int pass_left);
    template void NtesukiMove::setCheckmateSuccess<WHITE>(int pass_left);
    template void NtesukiMove::setCheckmateFail<BLACK>(int pass_left);
    template void NtesukiMove::setCheckmateFail<WHITE>(int pass_left);
    template void NtesukiMove::setImmediateCheckmate<BLACK>();
    template void NtesukiMove::setImmediateCheckmate<WHITE>();
  }
}
