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
			  PathEncoding&
			  path,
			  PdNtesukiTable& table,
			  bool verbose)
  : node_count(0),
    verbose(verbose),
    proof_count(0),
    proof_success_count(0),
    disproof_count(0),
    disproof_success_count(0),
    debug(false),
    state(state),
    gam(gam),
    gdm(gdm),
    path(path),
    table(table)
{
}

osl::ntesuki::NtesukiSimulationSearcher::
~NtesukiSimulationSearcher()
{
  if (verbose)
    std::cerr << "~NtesukiSimulationSeacher:\t("
	      << node_count
	      << ")\tproof(" << proof_success_count << "/" << proof_count
	      << ")\tdisproof(" << disproof_success_count << "/" << disproof_count
	      << ")" << std::endl;
}

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackProof<BLACK>(const HashKey& key,
			    PdNtesukiRecord *record,
			    const PdNtesukiRecord* record_orig,
			    const unsigned int passLeft,
			    unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackProof<WHITE>(const HashKey& key,
			    PdNtesukiRecord *record,
			    const PdNtesukiRecord* record_orig,
			    const unsigned int passLeft,
			    unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseProof<BLACK>(const HashKey& key,
			     PdNtesukiRecord *record,
			     const PdNtesukiRecord* record_orig,
			     const unsigned int passLeft,
			     unsigned short distance,
			     const Position& last_to);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseProof<WHITE>(const HashKey& key,
			     PdNtesukiRecord *record,
			     const PdNtesukiRecord* record_orig,
			     const unsigned int passLeft,
			     unsigned short distance,
			     const Position& last_to);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackDisproof<BLACK>(const HashKey& key,
			       PdNtesukiRecord *record,
			       const PdNtesukiRecord* record_orig,
			       const unsigned int passLeft,
			       unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromAttackDisproof<WHITE>(const HashKey& key,
			       PdNtesukiRecord *record,
			       const PdNtesukiRecord* record_orig,
			       const unsigned int passLeft,
			       unsigned short distance);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseDisproof<BLACK>(const HashKey& key,
				PdNtesukiRecord *record,
				const PdNtesukiRecord* record_orig,
				const unsigned int passLeft,
				unsigned short distance,
				const Position& last_to);

template bool osl::ntesuki::NtesukiSimulationSearcher::
startFromDefenseDisproof<WHITE>(const HashKey& key,
				PdNtesukiRecord *record,
				const PdNtesukiRecord* record_orig,
				const unsigned int passLeft,
				unsigned short distance,
				const Position& last_to);

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
