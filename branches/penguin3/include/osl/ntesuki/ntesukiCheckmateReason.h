#ifndef _NTESUKI_CHECKMATE_REASON_H
#define _NTESUKI_CHECKMATE_REASON_H

#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"
#include <iostream>
namespace osl
{
  namespace ntesuki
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
    std::ostream& operator<<(std::ostream& os, const osl::ntesuki::Reason& reason);

    /**
     * Keeps the reason of why a node was prooved/disprooved.
     * Main use is for debug, but may also be used for collecting
     * statistical values.
     */
    class NtesukiCheckmateReason
    {
    public:
    private:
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
      Reason reason(const HashKey& key) const;
    };
  } // namespace ntesuki
} // namespace osl

#endif /* _NTESUKI_CHECKMATE_REASON_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
