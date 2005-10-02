#include "osl/ntesuki/ntesukiCheckmateReason.h"
#include "osl/ntesuki/ntesukiExceptions.h"

std::ostream& osl::ntesuki::
operator<<(std::ostream& os, const osl::ntesuki::Reason& reason)
{
  switch (reason)
  {
  case osl::ntesuki::NO_REASON:
    os << "NO_REASON\n";
    break;
  case osl::ntesuki::PROOF_BY_CHILDCACHE:
    os << "PROOF_BY_CHILDCACHE\n";
    break;
  case osl::ntesuki::PROOF_BY_DOUNDO:
    os << "PROOF_BY_DOUNDO\n";
    break;
  case osl::ntesuki::DISPROOF_BY_CHILDCACHE:
    os << "DISPROOF_BY_CHILDCACHE\n";
    break;
  case osl::ntesuki::DISPROOF_BY_PASS:
    os << "DISPROOF_BY_PASS\n";
    break;
  case osl::ntesuki::DISPROOF_BY_LOOP:
    os << "DISPROOF_BY_LOOP\n";
    break;
  case osl::ntesuki::DISPROOF_BY_ATTACKBACK:
    os << "DISPROOF_BY_ATTACKBACK\n";
    break;
  case osl::ntesuki::DISPROOF_BY_DOUNDO:
    os << "DISPROOF_BY_DOUNDO\n";
    break;
  default:
    abort();
  }
  return os;
}

void osl::ntesuki::NtesukiCheckmateReason::
proofByChildCache (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(PROOF_BY_CHILDCACHE,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isProofByChildCache(const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == PROOF_BY_CHILDCACHE;
}

/** For nodes proved after an applyMove */
void osl::ntesuki::NtesukiCheckmateReason::
proofByDoUndo (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(PROOF_BY_DOUNDO,
						 passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isProofByDoUndo(const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == PROOF_BY_DOUNDO;
}

void osl::ntesuki::NtesukiCheckmateReason::
disproofByChildCache (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(DISPROOF_BY_CHILDCACHE,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isDisproofByChildCache (const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);

  return (i->second.reason) == DISPROOF_BY_CHILDCACHE;
}

void osl::ntesuki::NtesukiCheckmateReason::
disproofByPass (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(DISPROOF_BY_PASS,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isDisproofByPass (const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == DISPROOF_BY_PASS;
}

/** For nodes disproved by a loop */
void osl::ntesuki::NtesukiCheckmateReason::
disproofByLoop (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(DISPROOF_BY_LOOP,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isDisproofByLoop (const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == DISPROOF_BY_LOOP;
}

void osl::ntesuki::NtesukiCheckmateReason::
disproofByAttackBack (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(DISPROOF_BY_ATTACKBACK,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isDisproofByAttackBack (const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == DISPROOF_BY_ATTACKBACK;
}

void osl::ntesuki::NtesukiCheckmateReason::
disproofByDoUndo (const HashKey& key, int passLimit, bool inSimulation)
{
  reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
		    (key, ReasonAndCondition(DISPROOF_BY_DOUNDO,
					     passLimit, inSimulation)));
}

bool osl::ntesuki::NtesukiCheckmateReason::
isDisproofByDoUndo (const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return (i->second.reason) == DISPROOF_BY_DOUNDO;
}

int  osl::ntesuki::NtesukiCheckmateReason::
passLimit(const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return i->second.passLimit;
}

bool osl::ntesuki::NtesukiCheckmateReason::
isInSimulation(const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return i->second.inSimulation;
}

osl::ntesuki::Reason osl::ntesuki::NtesukiCheckmateReason::
reason(const HashKey& key) const
{
  ReasonMap::const_iterator i = reasonMap.find (key);
  ntesuki_assert(reasonMap.end() != i);
  
  return i->second.reason;
}
