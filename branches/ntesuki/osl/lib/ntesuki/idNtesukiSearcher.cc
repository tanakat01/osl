#include "osl/ntesuki/idNtesukiSearcher.tcc"

/* ===================
 * Constructor / Destructor
 */
osl::ntesuki::IdNtesukiSearcher::
IdNtesukiSearcher(State& state,
		NtesukiMoveGenerator *mg,
		unsigned int table_limit,
		volatile int *stop_flag,
		bool verbose,
		int maxPass)
  : state(state), mg(mg),
    node_count(0),
    maxPass(maxPass),  verbose(verbose), stop_flag(stop_flag),
    path(state.getTurn()),
    table(table_limit, verbose),
    simulator(state, mg, path, table, PdNtesukiRecord::no_is, verbose),
    blockByAttackBack(0), blockByPass(0),
    pass_count(0), pass_success_count(0),
    pass_attack_count(0), pass_attack_success_count(0)
{
  if (this->maxPass > (int)PdNtesukiRecord::SIZE)
    this->maxPass = PdNtesukiRecord::SIZE;
}

osl::ntesuki::IdNtesukiSearcher::
~IdNtesukiSearcher()
{
  if (verbose)
  {
    std::cerr << "~IdNtesukiSearcher "
	      << table.size()
	      << "/" << node_count
	      << "/" << read_node_limit << "\t"
	      << "pass(" << pass_success_count << "/" << pass_count << ")\t"
	      << "pass_a(" << pass_attack_success_count
	      << "/" << pass_attack_count << ")\n"
      ;
  }
}

PdNtesukiTable& 
osl::ntesuki::IdNtesukiSearcher::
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
    template int IdNtesukiSearcher::search<BLACK>();
    template int IdNtesukiSearcher::search<WHITE>();
  }
}


