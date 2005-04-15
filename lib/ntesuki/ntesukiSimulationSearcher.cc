#include "osl/ntesuki/ntesukiSimulationSearcherProof.tcc"
#include "osl/ntesuki/ntesukiSimulationSearcherDisproof.tcc"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

typedef NumEffectState state_t;

/* Constructor/ Destructor
 */
osl::ntesuki::NtesukiSimulationSearcher::
NtesukiSimulationSearcher(state_t& state,
			  NtesukiAttackMoveGenerator *gam,
			  NtesukiDefenseMoveGenerator *gdm,
			  PdNtesukiTable& table,
			  PathEncoding path,
			  check_t& checkmate_searcher,
			  NtesukiCheckmateReason& ntesukiCheckmateReason,
			  bool verbose)
  : node_count(0),
    verbose(verbose),
    debug(false),
    path(path),
    state(state),
    gam(gam),
    gdm(gdm),
    table(table),
    checkmate_searcher(checkmate_searcher),
    ntesukiCheckmateReason(ntesukiCheckmateReason)
{
}

osl::ntesuki::NtesukiSimulationSearcher::
~NtesukiSimulationSearcher()
{
  if (debug)
    std::cerr << "NtesukiSimulationSeacher:\t("
	      << node_count
	      << ")" << std::endl;
}

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackProof<BLACK>(const HashKey& key,
			    const HashKey& key_orig,
			    const unsigned int passLeft,
			    unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackProof<WHITE>(const HashKey& key,
			       const HashKey& key_orig,
			       const unsigned int passLeft,
			       unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseProof<BLACK>(const HashKey& key,
			     const HashKey& key_orig,
			     const unsigned int passLeft,
			     unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseProof<WHITE>(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackDisproof<BLACK>(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackDisproof<WHITE>(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseDisproof<BLACK>(const HashKey& key,
			  const HashKey& key_orig,
			  const unsigned int passLeft,
			  unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseDisproof<WHITE>(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance);

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
