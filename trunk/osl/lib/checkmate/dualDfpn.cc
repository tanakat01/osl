/* dualDfpn.cc
 */
#include "osl/checkmate/dualDfpn.h"
#include "osl/checkmate/dfpn.h"
#include "osl/repetitionCounter.h"
#include <iostream>
#define SHARE_TABLE

struct osl::checkmate::DualDfpn::Shared
{
  CArray<DfpnTable,2> table;  
  size_t main_node_count;
  size_t simulation_count;
  Shared() : main_node_count(0), simulation_count(0)
  {
    table[BLACK].setAttack(BLACK);
    table[WHITE].setAttack(WHITE);
  }
  ~Shared()
  {
    showStats();
  }
  void showStats()
  {
#ifdef DFPN_DEBUG
    std::cerr << "shared " << main_node_count << "\n";
    table[0].showStats();
    table[1].showStats();
#endif
  }
};

struct osl::checkmate::DualDfpn::Local
{
  CArray<Dfpn,2> dfpn;
  CArray<DfpnTable,2> table;
  size_t local_node_count;
  Local() : local_node_count(0)
  {
  }
};

/* ------------------------------------------------------------------------- */

osl::checkmate::
DualDfpn::DualDfpn(size_t limit)
  : shared(new Shared), local(new Local)
{
#ifdef SHARE_TABLE
  local->dfpn[BLACK].setTable(&(shared->table[BLACK]));
  local->dfpn[WHITE].setTable(&(shared->table[WHITE]));
#else
  local->dfpn[BLACK].setTable(&(local->table[BLACK]));
  local->dfpn[WHITE].setTable(&(local->table[WHITE]));
#endif
}

osl::checkmate::
DualDfpn::DualDfpn(const DualDfpn& src)
  : shared(src.shared), local(new Local)
{
#ifdef SHARE_TABLE
  local->dfpn[BLACK].setTable(&(shared->table[BLACK]));
  local->dfpn[WHITE].setTable(&(shared->table[WHITE]));
#else
  local->dfpn[BLACK].setTable(&(local->table[BLACK]));
  local->dfpn[WHITE].setTable(&(local->table[WHITE]));
#endif
}

osl::checkmate::
DualDfpn::~DualDfpn()
{
}

template <osl::Player P>
bool
#ifdef __GNUC__
__attribute__ ((noinline))
#endif
 osl::checkmate::
DualDfpn::isWinningState(int node_limit, NumEffectState& state, 
			 const HashKey& key, const PathEncoding& path,
			 Move& best_move, Move last_move)
{
  assert(state.getTurn() == P);
  Dfpn& dfpn = local->dfpn[P];
  const ProofDisproof pdp = dfpn.hasCheckmateMove(state, key, path, node_limit, best_move);
  const size_t count = dfpn.nodeCount();
  local->local_node_count += count;
  shared->main_node_count += count;
  return pdp.isCheckmateSuccess();
}

bool osl::checkmate::
DualDfpn::isWinningState(int node_limit, NumEffectState& state, 
			   const HashKey& key, const PathEncoding& path,
			   Move& best_move, Move last_move)
{
  if (state.getTurn() == BLACK)
    return isWinningState<BLACK>(node_limit, state, key, path, best_move, last_move);
  else
    return isWinningState<WHITE>(node_limit, state, key, path, best_move, last_move);
}

template <osl::Player P>
bool
#ifdef __GNUC__
__attribute__ ((noinline))
#endif
 osl::checkmate::
DualDfpn::isLosingState(int node_limit, NumEffectState& state, 
			const HashKey& key, const PathEncoding& path,
			Move last_move)
{
  assert(state.getTurn() == P);
  Dfpn& dfpn = local->dfpn[alt(P)];
  const ProofDisproof pdp = dfpn.hasEscapeMove(state, key, path, node_limit, last_move);
  const size_t count = dfpn.nodeCount();
  local->local_node_count += count;
  shared->main_node_count += count;
  return pdp.isCheckmateSuccess();
}

bool osl::checkmate::
DualDfpn::isLosingState(int node_limit, NumEffectState& state, 
			  const HashKey& key, const PathEncoding& path,
			  Move last_move)
{
  if (state.getTurn() == BLACK)
    return isLosingState<BLACK>(node_limit, state, key, path, last_move);
  else
    return isLosingState<WHITE>(node_limit, state, key, path, last_move);
}

void osl::checkmate::
DualDfpn::writeRootHistory(const RepetitionCounter& counter,
			   const MoveStack& moves,
			   const SimpleState& state, Player attack)
{
  Dfpn& dfpn = local->dfpn[attack];
  for (int i=0; i<counter.checkCount(attack); ++i)
  {
    const HashKey& key = counter.history().top(i);
    if (key != counter.history().top(0)) // ignore current state
    {
      dfpn.setVisiting(key);
    }
    assert(moves.hasLastMove(i+1)); // oops, different index
    if (! moves.hasLastMove(i+1))
      break;
  }
}

void osl::checkmate::
DualDfpn::setVerbose(int level)
{
}

int osl::checkmate::
DualDfpn::distance(Player attack, const HashKey& key) const
{
  return local->dfpn[attack].distance(key);
}

size_t osl::checkmate::
DualDfpn::mainNodeCount() const
{
  // return shared->main_node_count;
  return shared->table[BLACK].totalSize() + shared->table[WHITE].totalSize();
}

size_t osl::checkmate::
DualDfpn::totalNodeCount() const
{
  return shared->main_node_count + shared->simulation_count;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
