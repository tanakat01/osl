#ifndef _TEMPLATE_H
#define _TEMPLATE_H

#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"
namespace osl
{
  namespace ntesuki
  {
    /**
     * Keeps the reason of why a node was prooved/disprooved.
     * Main use is for debug, but may also be used for collecting
     * statistical values.
     */
    class NtesukiCheckmateReason
    {
      enum Reason
      {
	NO_REASON,
	PROOF_BY_CHILDCACHE,
	PROOF_BY_DOUNDO,
	DISPROOF_BY_CHILDCACHE,
	DISPROOF_BY_PASS,
	DISPROOF_BY_LOOP,
	DISPROOF_BY_ATTACKBACK,
	DISPROOF_BY_DOUNDO,
      };

      /** To keep how the node was {,dis}prooved */
      struct ReasonAndCondition
      {
	Reason reason;
	int passLimit;
	bool inSimulation;

	ReasonAndCondition(const Reason reason, int passLimit, bool inSimulation)
	  : reason(reason), passLimit(passLimit), inSimulation(inSimulation)
	{}
      };

      typedef stl::hash_map<HashKey, ReasonAndCondition> ReasonMap;
      ReasonMap reasonMap;

    public:
      /**
       * Proof
       */
      /** For nodes proved by a child with proof=0 */
      void proofByChildCache (const HashKey& key, int passLimit, bool inSimulation);
      bool isProofByChildCache(const HashKey& key) const;

      /** For nodes proved after an applyMove */
      void proofByDoUndo (const HashKey& key, int passLimit, bool inSimulation);
      bool isProofByDoUndo(const HashKey& key) const;

      /**
       * Disproof
       */
      /** For nodes disproved by a child with disproof=0 */
      void disproofByChildCache (const HashKey& key, int passLimit, bool inSimulation);
      bool isDisproofByChildCache (const HashKey& key) const;

      /** For nodes disproved by a pass */
      void disproofByPass (const HashKey& key, int passLimit, bool inSimulation);
      bool isDisproofByPass (const HashKey& key) const;

      /** For nodes disproved by a loop */
      void disproofByLoop (const HashKey& key, int passLimit, bool inSimulation);
      bool isDisproofByLoop (const HashKey& key) const;

      /** For nodes disproved by an attack back */
      void disproofByAttackBack (const HashKey& key, int passLimit, bool inSimulation);
      bool isDisproofByAttackBack (const HashKey& key) const;

      /** For nodes disproved after an applyMove */
      void disproofByDoUndo (const HashKey& key, int passLimit, bool inSimulation);
      bool isDisproofByDoUndo (const HashKey& key) const;

      /**
       * Other information
       */
      int passLimit(const HashKey& key) const;
      bool isInSimulation(const HashKey& key) const;
    };

    /* ========================================================================
     * Implementation
     * ========================================================================
     */
    void NtesukiCheckmateReason::
    proofByChildCache (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(PROOF_BY_CHILDCACHE,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isProofByChildCache(const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == PROOF_BY_CHILDCACHE;
    }

    /** For nodes proved after an applyMove */
    void NtesukiCheckmateReason::
    proofByDoUndo (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(PROOF_BY_DOUNDO,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isProofByDoUndo(const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == PROOF_BY_DOUNDO;
    }

    void NtesukiCheckmateReason::
    disproofByChildCache (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(DISPROOF_BY_CHILDCACHE,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isDisproofByChildCache (const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == DISPROOF_BY_CHILDCACHE;
    }

    void NtesukiCheckmateReason::
    disproofByPass (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(DISPROOF_BY_PASS,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isDisproofByPass (const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == DISPROOF_BY_PASS;
    }

    /** For nodes disproved by a loop */
    void NtesukiCheckmateReason::
    disproofByLoop (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(DISPROOF_BY_LOOP,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isDisproofByLoop (const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == DISPROOF_BY_LOOP;
    }

    void NtesukiCheckmateReason::
    disproofByAttackBack (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(DISPROOF_BY_ATTACKBACK,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isDisproofByAttackBack (const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == DISPROOF_BY_ATTACKBACK;
    }

    /** For nodes disproved after an applyMove */
    void NtesukiCheckmateReason::
    disproofByDoUndo (const HashKey& key, int passLimit, bool inSimulation)
    {
      reasonMap.insert (std::make_pair<HashKey, ReasonAndCondition>
			(key, ReasonAndCondition(DISPROOF_BY_DOUNDO,
						 passLimit, inSimulation)));
    }

    bool NtesukiCheckmateReason::
    isDisproofByDoUndo (const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return (i->second.reason) == DISPROOF_BY_DOUNDO;
    }

    /**
     * Other information
     */
    int  NtesukiCheckmateReason::
    passLimit(const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return i->second.passLimit;
    }

    bool NtesukiCheckmateReason::
    isInSimulation(const HashKey& key) const
    {
      ReasonMap::const_iterator i = reasonMap.find (key);
      assert(reasonMap.end() != i);

      return i->second.inSimulation;
    }

  } // namespace ntesuki
} // namespace osl

#endif /* _TEMPLATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
