/* dfpnParallel.h
 */
#ifndef OSL_DFPNPARALLEL_H
#define OSL_DFPNPARALLEL_H

#include "osl/checkmate/dfpn.h"

namespace osl
{
  namespace checkmate
  {
    struct DfpnShared
    {
      volatile bool stop_all;
      CArray<volatile bool, 32> restart_thread;
      CArray<HashKey, 32> restart_key;
      DfpnShared() : stop_all(false)
      {
	restart_thread.fill(false);
      }
      void restartThreads(const HashKey& key, unsigned int threads)
      {
	for (int i=0; i<32; ++i)
	  if ((1u << i) & threads) {
	    restart_thread[i] = true;
	    restart_key[i] = key;
	  }
      }
    };
#ifdef OSL_DFPN_SMP
    class DfpnParallel : boost::noncopyable
    {
    private:
      DfpnTable *table;
      boost::scoped_array<Dfpn> workers;
      size_t num_threads;
      // working data
      const NumEffectState *state;
      HashKey key;
      PathEncoding path;
      Move last_move;
      size_t limit;
      struct WorkerData
      {
	Move best_move;
	PieceStand proof;
	ProofDisproof result;
      };
      boost::scoped_array<WorkerData> worker_data;
      DfpnShared shared;
    public:
      explicit DfpnParallel(size_t num_threads=0);
      ~DfpnParallel();
      void setTable(DfpnTable *new_table);
      
      const ProofDisproof 
      hasCheckmateMove(const NumEffectState& state, const HashKey& key,
		       const PathEncoding& path, size_t limit, Move& best_move,
		       Move last_move=Move::INVALID(), vector<Move> *pv=0);
      const ProofDisproof 
      hasCheckmateMove(const NumEffectState& state, const HashKey& key,
		       const PathEncoding& path, size_t limit, Move& best_move, PieceStand& proof,
		       Move last_move=Move::INVALID(), vector<Move> *pv=0);
      const ProofDisproof
      hasEscapeMove(const NumEffectState& state, 
		    const HashKey& key, const PathEncoding& path, 
		    size_t limit, Move last_move);

      size_t nodeCount() const;
      const DfpnTable& currentTable() const { return *table; }
      void analyze(const PathEncoding& path,
		   const NumEffectState& state, const vector<Move>& moves) const;

      class AttackWorker;
      class DefenseWorker;
      friend class AttackWorker;
      friend class DefenseWorker;
    };
#endif
  }
}


#endif /* OSL_DFPNPARALLEL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
