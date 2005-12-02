#include "osl/ntesuki/ntesukiSearcher.tcc"

/* ===================
 * Constructor / Destructor
 */
osl::ntesuki::NtesukiSearcher::
NtesukiSearcher(State& state,
		NtesukiMoveGenerator *mg,
		unsigned int table_limit,
		volatile bool *stop_flag,
		bool verbose,
		int maxPass)
  : state(state), mg(mg),
    node_count(0),
    maxPass(maxPass),  verbose(verbose), stop_flag(stop_flag),
    path(state.getTurn()),
    table(table_limit, verbose),
    simulator(state, mg, path, table, verbose),
    blockByAttackBack(0), blockByPass(0),
    attack_back_estimated_proof(ProofDisproof::BigProofNumber),
    attack_back_estimated_disproof(ProofDisproof::BigProofNumber),
    pass_estimated_proof(1),
    pass_estimated_disproof(1),
    pass_proof(10),
    pass_disproof(50),
    pass_count(0), pass_success_count(0),
    pass_attack_count(0), pass_attack_success_count(0),
    isshogi_defense_count(0), isshogi_defense_success_count(0),
    isshogi_attack_count(0), isshogi_attack_success_count(0)
{
  if (this->maxPass > (int)PdNtesukiRecord::SIZE)
    this->maxPass = PdNtesukiRecord::SIZE;
}

osl::ntesuki::NtesukiSearcher::
~NtesukiSearcher()
{
  if (verbose)
  {
    std::cerr << "~NtesukiSearcher "
	      << table.size()
	      << "/" << node_count
	      << "/" << read_node_limit << "\t"
	      << "pass(" << pass_success_count << "/" << pass_count << ")\t"
	      << "pass_a(" << pass_attack_success_count
	      << "/" << pass_attack_count << ")\t"
	      << "is_att(" << isshogi_attack_success_count
	      << "/" << isshogi_attack_count << ")\n"
	      << "is_def(" << isshogi_defense_success_count
	      << "/" << isshogi_defense_count << ")\n"
      ;
  }
}

PdNtesukiTable& 
osl::ntesuki::NtesukiSearcher::
getTable()
{
  return table;
}

/* explicit instantiation
 */
namespace osl
{
  namespace ntesuki
  {
    template int NtesukiSearcher::search<BLACK>();
    template int NtesukiSearcher::search<WHITE>();

    template class NtesukiSearcher::StateModifier<BLACK>;
    template class NtesukiSearcher::StateModifier<WHITE>;
  }
}


