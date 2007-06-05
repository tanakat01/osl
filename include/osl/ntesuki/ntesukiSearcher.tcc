/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"
// for release, inline the following templates as well
#ifdef NDEBUG
# include "osl/ntesuki/ntesukiMove.tcc"
# include "osl/ntesuki/ntesukiRecord.tcc"
//# include "osl/move_generator/escape.tcc"
#endif


using namespace osl;
using namespace osl::ntesuki;

/* 409600 nodes at root node for MTDF
 * (/ 40960 8) => 5120
 *  cf. 1600 for brinkmate searcher
 */
const int READ_ATTACK_BACK_LIMIT = 5120;

#ifndef NDEBUG
#define RETURN(val)							\
  if (record->getValueWithPath<A>(pass_left, path).proof() == 0)\
    ntesuki_assert(record->getValueWithPath<A>(pass_left, path).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValueWithPath<A>(pass_left, path).disproof() == 0)\
    ntesuki_assert(record->getValueWithPath<A>(pass_left, path).proof() > ProofDisproof::PROOF_LIMIT);\
  ntesuki_assert(val.isFinal() == record->getValueWithPath<A>(pass_left, path).isFinal());\
  return val
#else
#define RETURN(val) return val
#endif

#define RETURN_ON_STOP \
  if (node_count > read_node_limit || *stop_flag)\
    return

/* ===================
 * misc
 */
static
unsigned int addWithSaturation(unsigned int limit, 
			       unsigned int l, unsigned int r)
{
  if (limit < l)
    return limit;
  const unsigned int sum = l+r;
  if (limit < sum)
    return limit;
  // guard against overflow
  if (sum < l)
    return limit;
  ntesuki_assert(r <= sum);
  return sum;
}

struct PlayMoveLock
{
  std::vector<Move>& mlist;

  PlayMoveLock(std::vector<Move>& l,
	       const osl::Move& m)
    : mlist(l)
  {
    mlist.push_back(m);
  }

  ~PlayMoveLock()
  {
    mlist.pop_back();
  }
};

struct LockGC
{
  osl::ntesuki::NtesukiTable& table;
  LockGC(osl::ntesuki::NtesukiTable& t)
    : table(t)
  {
    table.lockGC();
  }

  ~LockGC()
  {
    table.unlockGC();
  }
};

/* ===================
 *  Attack helper
 */
template <class Search,Player T>
class 
osl::ntesuki::NtesukiSearcher::
AttackHelper
{
  unsigned int proof_limit, disproof_limit, pass_left;
  Search* searcher;
  NtesukiResult& result;
  NtesukiRecord* record;
  const NtesukiRecord* oracle_attack;
  const NtesukiRecord* oracle_defense;
  int distance;
  int gyakuoute_count;
  const Move last_move;
public:
  AttackHelper(Search* searcher,
	       NtesukiResult& result,
	       NtesukiRecord* record,
	       const NtesukiRecord* oracle_attack,
	       const NtesukiRecord* oracle_defense,
	       unsigned int proof_limit,
	       unsigned int disproof_limit,
	       unsigned int pass_left,
	       int distance,
	       int gyakuoute_count,
	       const Move last_move)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left),
      searcher(searcher),  result(result), record(record),
      oracle_attack(oracle_attack), oracle_defense(oracle_defense),
      distance(distance), gyakuoute_count(gyakuoute_count),
      last_move(last_move)
  {
  }
	
  void operator()(Position last_to)
  {
    result = (*searcher).template defense<PlayerTraits<T>::opponent>
      (record, oracle_attack, oracle_defense,
       proof_limit, disproof_limit, pass_left,
       distance, gyakuoute_count, last_move);
  }
}; // AttackHelper

/* ===================
 *  Call Simulation Attack
 */
template <class Search,Player T>
class 
osl::ntesuki::NtesukiSearcher::
CallSimulationAttack
{
  Search &simulator;
  NtesukiTable& table;
  NtesukiRecord *record;
  const NtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;
  const Move last_move;

public:
  CallSimulationAttack(Search& simulator,
		       NtesukiTable& table,
		       NtesukiRecord *record,
		       const NtesukiRecord *record_orig,
		       unsigned int pass_left,
		       int distance,
		       bool& simulation_result,
		       const Move last_move)
    : simulator(simulator), table(table),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result),
      last_move(last_move)
  {
  }
	
  void operator()(Position last_to)
  {
    LockGC glock(table);
    simulation_result = simulator.template
      startFromDefenseDisproof<PlayerTraits<T>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
}; // Call Simulation Attack

/* ===================
  *  Defense helper
  */
template <class Search,Player T>
class
osl::ntesuki::NtesukiSearcher::
DefenseHelper
{
  unsigned int proof_limit, disproof_limit, pass_left;
  Search* searcher;
  NtesukiResult& result;
  NtesukiRecord* record;
  const NtesukiRecord* oracle_attack;
  const NtesukiRecord* oracle_defense;

  int distance;
  int gyakuoute_count;

  const Move last_move;

public:
  DefenseHelper(Search* searcher,
		NtesukiResult& result,
		NtesukiRecord* record,
		const NtesukiRecord* oracle_attack,
		const NtesukiRecord* oracle_defense,
		unsigned int proof_limit,
		unsigned int disproof_limit,
		unsigned int pass_left,
		int distance,
		int gyakuoute_count,
		const Move last_move)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left), searcher(searcher), result(result), record(record),
      oracle_attack(oracle_attack), oracle_defense(oracle_defense),
      distance(distance), gyakuoute_count(gyakuoute_count),
      last_move(last_move)
  {
  }

  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<T>::opponent>
      (record,  oracle_attack, oracle_defense,
       proof_limit, disproof_limit,
       pass_left, distance, gyakuoute_count,
       last_move);
  }
};// DefenseHelper

/* ===================
 *  Call Simulation Defense
 */
template <class Search,Player T>
class 
osl::ntesuki::NtesukiSearcher::
CallSimulationDefense
{
  Search &simulator;
  NtesukiTable &table;
  NtesukiRecord *record;
  const NtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;
  const Move last_move;
public:
  CallSimulationDefense(Search& simulator,
			NtesukiTable& table,
			NtesukiRecord *record,
			const NtesukiRecord *record_orig,
			unsigned int pass_left,
			int distance,
			bool& simulation_result,
			const Move last_move)
    : simulator(simulator), table(table),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result),
      last_move(last_move)
  {
  }
	
  void operator()(Position last_to)
  {
    LockGC glock(table);
    simulation_result = simulator.template
      startFromAttackProof<PlayerTraits<T>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
}; // Call Simulation Defense

template <Player T>
void osl::ntesuki::NtesukiSearcher::
simulateSiblingsFail(NtesukiRecord *record,
		     NtesukiRecord *record_best,
		     int pass_left,
		     unsigned short distance,
		     unsigned int& success_count,
		     unsigned int& total_count)
{
  LockGC glock(table);

  const Player A = T;
  if (!record_best) return;
  ntesuki_assert(record_best);

  NtesukiMoveList moves;
  mg->generate<T>(state, moves);

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
    NtesukiRecord *record_child = table.allocateWithMove(record,
							 distance + 1,
							 move);
    if (record_child == 0)
    {
      *stop_flag = TableLimitReached;
      return;
    }
    ntesuki_assert(record_child);
    if (record_child == record_best) continue;
    if (record_child->isVisited()) continue;
    if (move.isCheckmateFail<A>(pass_left)) continue;

    ntesuki_assert(record_child);
    const PathEncoding path_child(path, move.getMove());
    const NtesukiResult result_child = record_child->getValueWithPath<A>(pass_left,
									 path_child);
    if (result_child.isFinal())
    {
      continue;
    }

    bool simulation_result;
    total_count++;
    CallSimulationAttack<NtesukiSimulationSearcher, T>
      helper(simulator, table, record_child, record_best,
	     pass_left, distance + 1, simulation_result, move.getMove());
    TRY_DFPN;
    ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, move.getMove(), helper);
    CATCH_DFPN;
    RETURN_ON_STOP;

    if (simulation_result)
    {
      success_count++;
      ntesuki_assert(record_child->getValueWithPath<A>(pass_left,
						       path_child).isCheckmateFail());
      TRY_DFPN;
      move.setBySimulation();
      move.setCheckmateFail<A>(pass_left);
      CATCH_DFPN;
    }
  }
}

/* ===================
 * Count the increase of child nodes
 */
class CountChildLock
{
public:
  CountChildLock(NtesukiRecord* r,
		 const NtesukiTable& t)
    : record(r), table(t)
  {
    size_start = table.size();
  }

  ~CountChildLock()
  {
    record->addChildCount(table.size() - size_start);
  }
private:
  osl::ntesuki::NtesukiRecord* record;
  const osl::ntesuki::NtesukiTable& table;
  unsigned int size_start;
};


/* ===================
 * Attack
 */
template <Player T>
NtesukiResult osl::ntesuki::NtesukiSearcher::
attack(NtesukiRecord* record,
       const NtesukiRecord* oracle_attack,
       const NtesukiRecord* oracle_defense,
       unsigned int proof_limit, unsigned int disproof_limit,
       const int pass_left, unsigned short distance,
       int gyakuoute_count,
       const Move last_move)
{
  CountChildLock cclock(record, table);
  const Player A = T;
#ifndef NDEBUG
  const Player D = PlayerTraits<T>::opponent;
#endif
  ntesuki_assert(T == state.getTurn());
  ntesuki_assert(!EffectUtil::isKingInCheck(D, state));
  ntesuki_assert(proof_limit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);
  ntesuki_assert (record->getValueOr<A>(pass_left, path, iwscheme).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueOr<A>(pass_left, path, iwscheme).disproof()
		  < disproof_limit);

  RETURN_ON_STOP (record->getValueOr<A>(pass_left, path, iwscheme));

  ntesuki_assert (record->getValueOr<A>(pass_left, path, iwscheme).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueOr<A>(pass_left, path, iwscheme).disproof()
		  < disproof_limit);
  ntesuki_assert(record->getBestMove<A>(pass_left).isInvalid());
  
  record->distance = std::min(distance, record->distance);

  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);
  
  /* ノードの初期化． 必要なら FixedDepthSearcher も呼ばれる．
   */
  TRY_DFPN;
  if (record->setUpNode<T>())
  {
    const NtesukiResult result_cur =
      record->getValueWithPath<A>(pass_left, path);
    if (result_cur.isCheckmateSuccess())
    {
      /* By fixed searcher */
      ++immediate_win;
      RETURN (result_cur);
    }
    else if (result_cur.isCheckmateFail() && pass_left == 0)
    {
      RETURN (result_cur);
    }
  }
  CATCH_DFPN;

  /* iwsceme に応じて探索
   */
  NtesukiResult result_cur = record->getValueOr<A>(pass_left, path, iwscheme);
#if 0
  std::cerr << pass_left << "\t"
	    << record->getValueWithPath<A>(0, path) << "\t"
	    << record->getValueWithPath<A>(1, path) << "\t"
	    << "\tlimit(" << proof_limit << ", " << disproof_limit << ")\n";
#endif
  while ((result_cur.proof() < proof_limit) &&
	 (result_cur.disproof() < disproof_limit))
  {
    NtesukiResult result_st = ProofDisproof::Bottom();
    if (iwscheme == NtesukiRecord::no_iw)
    {
      /* Order は変えない
       */
      TRY_DFPN;
      result_st = attackWithOrder<T>(record, NULL, NULL,
				     proof_limit, disproof_limit,
				     pass_left, distance,
				     gyakuoute_count, last_move);
      
      CATCH_DFPN;
      RETURN_ON_STOP (result_cur);
    }// no_iw
    else if (iwscheme == NtesukiRecord::strict_iw)
    {
      /* 必ず小さい方から探索
       */
      for (int pass_left_child = 0; pass_left_child <= pass_left; pass_left_child++)
      {
	NtesukiResult result_st = record->getValueWithPath<A>(pass_left_child, path);
	if (!result_st.isCheckmateFail())
	{
#if 0
	  std::cerr << record->getValueOr<A>(pass_left, path, iwscheme)<< "\t";
	  std::cerr << pass_left_child << "/" << pass_left << "\t" << record->getValueWithPath<A>(pass_left_child, path)
		    << "\tlimit(" << proof_limit << ", " << disproof_limit << ")\n";
#endif
	  ntesuki_assert(result_st.proof() < proof_limit);
	  ntesuki_assert(result_st.disproof() < disproof_limit);
	  NtesukiResult result_st;
	  TRY_DFPN;      
	  result_st = attackWithOrder<T>(record, NULL, NULL,
					 proof_limit, disproof_limit,
					 pass_left_child, distance,
					 gyakuoute_count, last_move);
	  
	  CATCH_DFPN;
	  RETURN_ON_STOP (result_cur);
	  break;
	}
      }
    }// strict_iw
    else if (iwscheme == NtesukiRecord::pn_iw)
    {
      /* proof number の小さい方から探索
       */
      unsigned int p_min = ProofDisproof::BigProofNumber,
	p_2nd = ProofDisproof::BigProofNumber;
      int pass_left_best = -1;
      for (int pass_left_child = 0; pass_left_child <= pass_left; pass_left_child++)
      {
	NtesukiResult result_st = record->getValueWithPath<A>(pass_left_child, path);
	if (result_st.isCheckmateFail()) continue;
	
	const unsigned int proof = result_st.proof();
	if (proof < p_min)
	{
	  pass_left_best = pass_left_child;
	  p_2nd = p_min;
	  p_min = proof;
	}
	else if (proof < p_2nd)
	{
	p_2nd = proof;
	}
      }

      unsigned int proof_limit_child = std::min(proof_limit, p_2nd + 1);
      unsigned int disproof_limit_child = disproof_limit;
#if 0
      std::cerr << record->getValueOr<A>(pass_left, path, iwscheme)<< "\t";
      std::cerr << pass_left_best << "/" << pass_left << "\t" << record->getValueWithPath<A>(pass_left_best, path)
		<< "\tlimit(" << proof_limit_child << ", " << disproof_limit << ")\n";
#endif
      TRY_DFPN;      
      result_st = attackWithOrder<T>(record, NULL, NULL,
				     proof_limit_child, disproof_limit_child,
				     pass_left_best, distance,
				     gyakuoute_count, last_move);
      
      CATCH_DFPN;
      RETURN_ON_STOP (result_cur);
    }// pn_iw
    result_cur = record->getValueOr<A>(pass_left, path, iwscheme);
  }
  return result_cur;
}

template <Player T>
NtesukiResult osl::ntesuki::NtesukiSearcher::
attackWithOrder(NtesukiRecord* record,
		const NtesukiRecord* oracle_attack,
		const NtesukiRecord* oracle_defense,
		unsigned int proof_limit, unsigned int disproof_limit,
		const int pass_left, unsigned short distance,
		int gyakuoute_count,
		const Move last_move)
{
  ++node_count;

  const Player A = T;
  const Player D = PlayerTraits<T>::opponent;
  ntesuki_assert(T == state.getTurn());
  ntesuki_assert(!EffectUtil::isKingInCheck(D, state));
  ntesuki_assert(proof_limit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  RETURN_ON_STOP (record->getValueWithPath<A>(pass_left, path));
  const bool under_attack = EffectUtil::isKingInCheck(T, state);

  ntesuki_assert (record->getValueWithPath<A>(pass_left, path).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueWithPath<A>(pass_left, path).disproof()
		  < disproof_limit);
  ntesuki_assert(record->getBestMove<A>(pass_left).isInvalid());
  
  NtesukiRecord::VisitLock visitLock(record);
  record->distance = std::min(distance, record->distance);

  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);
  
  NtesukiMoveList moves;
  /* 攻め手の生成
   */
  TRY_DFPN;
  record->generateMoves<T>(moves, last_move);
  CATCH_DFPN;

  /* collect statistic information */
  ++attack_node_count;
  if (under_attack)
  {
    ++attack_node_under_attack_count;
  }
  attack_node_moves_count += moves.size();

  /* 攻め手がなくなる→失敗 */
  if (moves.empty())
  {
    TRY_DFPN;
    // set win for the defender
    record->setResult<D>(0, ProofDisproof::NoEscape(),
			 NtesukiMove::INVALID(), false);
    CATCH_DFPN;
    RETURN(ProofDisproof::NoCheckmate());
  }



  ntesuki_assert(!moves.empty());
  ntesuki_assert(record->getValueWithPath<A>(pass_left, path).proof() != 0);
  ntesuki_assert(record->getValueWithPath<A>(pass_left, path).disproof() != 0);

  /* 攻める手の実行
   */
  bool read_nopromote = false;
  bool use_old = false;
 old_child_rejuvinated_attack:

 re_search_attack:
  for (;;)
  {
    ntesuki_assert(record->getValueWithPath<A>(pass_left, path).proof() != 0);
    ntesuki_assert(record->getValueWithPath<A>(pass_left, path).disproof() != 0);
    unsigned int sum_disproof = 0,	//for non-old children
      max_disproof = 0;	//for old children
    unsigned int proof_child = ProofDisproof::BigProofNumber,
      proof_child2   = ProofDisproof::BigProofNumber,
      disproof_child = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    bool loop = false;
    bool pawn_checkmate = false;
    unsigned short min_old_child_age = SHRT_MAX;

    int average_cost = 0;
    int average_cost_count = 0;

    /* 手を選ぶ
     */
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      pawn_checkmate |= move.isPawnDropCheckmate();

      if (move.isCheckmateFail<A>(pass_left)) continue;
      if (!move.isCheck() && 0 == pass_left) continue;
      if (move.isPass()) continue;

      if (delay_nopromote &&
	  !read_nopromote && move.isNoPromote()) continue;
      if (move.getOrder() > pass_left) continue;

      unsigned int proof = move.h_a_proof;
      unsigned int disproof = move.h_a_disproof;

      if (tsumero_estimate && !move.isCheck())
      {
	proof = tsumero_estimate;
	disproof = 1;
      }

      average_cost += proof;
      average_cost_count++;

      NtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	if (record_child->isVisited())
	{
 	  /* ループ発見 */
	  /* defender の方からの王手千日手の可能性アリ
	   */
	  loop = true;
	  continue;
	}

	const PathEncoding path_child(path, move.getMove());
	NtesukiResult result_child;
	TRY_DFPN;
	result_child =
	  record_child->getValueAnd<A>(pass_left, path_child,
				       iwscheme, psscheme);
	CATCH_DFPN;
	proof = result_child.proof();
	disproof = result_child.disproof();

	if (0 == disproof)//不詰み / no brinkmate
	{
	  if (result_child == ProofDisproof::LoopDetection())
	  {
	    loop = true;
	    continue;
	  }
	  if (record_child->getValueWithPath<A>(pass_left, path_child) ==
	      ProofDisproof::PawnCheckmate())
	  {
	    move.setPawnDropCheckmate();
	    pawn_checkmate = true;
	  }

	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<A>(pass_left);
	  if (ptt_siblings_fail &&
	      !move.isCheck() &&
	      result_child != ProofDisproof::LoopDetection())
	  {
	    TRY_DFPN;
	    simulateSiblingsFail<T>(record, record_child, pass_left, distance,
				    sibling_attack_success_count,
				    sibling_attack_count);
	    CATCH_DFPN;
	    goto re_search_attack;
	  }
	  continue;
	}
	else if (0 == proof)//詰み / brinkmate
	{
	  if (record_child->getValueWithPath<A>(pass_left, path_child).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail<A>(pass_left);
	    pawn_checkmate = true;
	    continue;
	  }
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  move.setCheckmateSuccess<A>(pass_left);
	  TRY_DFPN;
	  record->setResult<A>(pass_left, ProofDisproof::Checkmate(),
			       move, false);
	  CATCH_DFPN;
	  RETURN (ProofDisproof::Checkmate());
	}

	if (record_child->distance <= record->distance)
	{
	  min_old_child_age = std::min(record_child->distance, min_old_child_age);
	  if (!use_old)
	  {
	    continue;
	  }
	}
	else if (use_old)
	{
	  use_old = false;
	  goto old_child_rejuvinated_attack;
	}
      }
    
      /* Proof Disproof の調整はここで */
      if (!move.isCheck())
      {
	proof += tsumero_cost;
	disproof += tsumero_cost;
      }

      if (!use_old)
      {
#ifdef MAX_FOR_SPLIT
	if (record->is_split)
	{
	  sum_disproof = std::max(disproof, sum_disproof);
	}
	else
	{
	  sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					   disproof, sum_disproof);
	}
#else
	sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					 disproof, sum_disproof);
#endif
      }
      else
      {
	max_disproof = std::max(disproof, max_disproof);
      }

      if (proof < proof_child)
      {
	best_move = &move;
	proof_child2 = proof_child;
	proof_child = proof;
	disproof_child = disproof;
      }
      else if (proof < proof_child2)
      {
	proof_child2 = proof;
      }
    }
    /* 選んだ手を吟味する
     */
    if (best_move == NULL)
    {
      if (!use_old)
      {
	use_old = true;
	continue;
      }

      if (delay_nopromote &&
	  !read_nopromote && (pass_left > 0 || pawn_checkmate))
      {
	read_nopromote = true;
	use_old = false;
	continue;
      }

      ntesuki_assert(proof_child == ProofDisproof::BigProofNumber);

      if (pawn_checkmate)/* 打歩詰めがあった */
      {
	if (delay_nopromote) assert(read_nopromote);

	TRY_DFPN;
	record->setResult<A>(pass_left, ProofDisproof::PawnCheckmate(),
			     NtesukiMove::INVALID(), false);
	CATCH_DFPN;
	RETURN (ProofDisproof::PawnCheckmate());
      }
      // pawn checkmate and loop??
      else if (loop) /* ループがあった */
      {
	record->setLoopWithPath<A>(pass_left, path);
	TRY_DFPN;
	record->setResult<A>(pass_left, NtesukiResult(1, 1),
			     NtesukiMove::INVALID(), false);
	CATCH_DFPN;
	RETURN (ProofDisproof::LoopDetection());
      }
      else /* 全ての手が普通に反証された */
      {
	TRY_DFPN;
	record->setResult<A>(pass_left, ProofDisproof::NoCheckmate(),
			     NtesukiMove::INVALID(), false);
	CATCH_DFPN;
	RETURN (ProofDisproof::NoCheckmate());
      }
    }

    ntesuki_assert(proof_child != 0);
    ntesuki_assert(sum_disproof < ProofDisproof::DISPROOF_LIMIT);

    /* we only have older children
     *  We might have to re-search
     */
    if (use_old)
    {
      sum_disproof = max_disproof;
      record->distance = min_old_child_age;
    }

    ntesuki_assert(sum_disproof != 0);
    ntesuki_assert(proof_child < ProofDisproof::PROOF_LIMIT);

    /* このノードの証明数・反証数を設定する
     */
    const NtesukiResult result_cur(proof_child, sum_disproof);
    record->setResult<A>(pass_left, result_cur,
			 NtesukiMove::INVALID(), false);

    /* 他を読む
     */
    if ((proof_limit <= proof_child) ||
	(disproof_limit <= sum_disproof))
    {
      ntesuki_assert(!result_cur.isFinal());
      RETURN (result_cur);
    }

    /* 手を試す
     */
    average_cost /= average_cost_count;
    const int step_cost = std::max(average_cost, 1);
    proof_child = std::min(proof_limit, proof_child2 + step_cost);
    ntesuki_assert(disproof_limit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproof_limit, disproof_child) - sum_disproof;

    NtesukiRecord *record_child = table.allocateWithMove(record, distance + 1,
							 *best_move);
    if (record_child == 0)
    {
      *stop_flag = TableLimitReached;
      RETURN (result_cur);
    }
    ntesuki_assert(record_child);
    const PathEncoding path_child(path, best_move->getMove());
    NtesukiResult result_child = record_child->getValueWithPath<A>(pass_left,
								   path_child);
    if (!result_child.isFinal())
    {
      if (best_move->isCheck())
      {
	oracle_attack = NULL;
      }

      AttackHelper<NtesukiSearcher, T> helper(this,
					      result_child,
					      record_child,
					      oracle_attack,
					      oracle_defense,
					      proof_child,
					      disproof_child,
					      pass_left,
					      distance + 1,
					      gyakuoute_count,
					      best_move->getMove());
      PlayMoveLock pml(moves_played, best_move->getMove());
      TRY_DFPN;
      ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP (result_cur);

      const NtesukiResult result_cur = record->getValueWithPath<A>(pass_left, path_child);
      if (result_cur.isFinal())
      {
	RETURN (result_cur);
      }
    }

    if (result_child.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      best_move->setCheckmateFail<A>(pass_left);
    }
    else if (result_child.isCheckmateSuccess())
    {
      best_move->setCheckmateSuccess<A>(pass_left);
      TRY_DFPN;
      record->setResult<A>(pass_left, ProofDisproof::Checkmate(),
			   *best_move, false);
      CATCH_DFPN;
      RETURN (ProofDisproof::Checkmate());
    }
    else if (result_child.isCheckmateFail())
    {
      if (result_child != ProofDisproof::LoopDetection())
      {
	best_move->setCheckmateFail<A>(pass_left);
      }

      if (result_child == ProofDisproof::PawnCheckmate())
      {
	best_move->setPawnDropCheckmate();
      }

      if (ptt_siblings_fail &&
	  !best_move->isCheck() &&
	  result_child != ProofDisproof::LoopDetection())
      {
	TRY_DFPN;
	simulateSiblingsFail<T>(record, record_child, pass_left, distance,
				sibling_attack_success_count,
				sibling_attack_count);
	CATCH_DFPN;
      }
    }
  }//for(;;)
}

template <Player T>
void osl::ntesuki::NtesukiSearcher::
simulateSiblingsSuccess(NtesukiRecord *record,
			NtesukiRecord *record_best,
			int pass_left,
			unsigned short distance,
			unsigned int& success_count,
			unsigned int& total_count)
{
  LockGC glock(table);

  const Player A = PlayerTraits<T>::opponent;
  if (!record_best) return;
  ntesuki_assert(record_best);
  ntesuki_assert(record_best->getValue<A>(pass_left).isCheckmateSuccess());

  NtesukiMoveList moves;
  mg->generate<T>(state, moves);

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    NtesukiMove& move = *move_it;
    NtesukiRecord *record_child = table.allocateWithMove(record,
							 distance + 1,
							 move);
    if (record_child == 0)
    {
      *stop_flag = TableLimitReached;
      return;
    }
    ntesuki_assert(record_child);
    if (record_child == record_best) continue;
    if (record_child->isVisited()) continue;
    
    ntesuki_assert(record_child);
    const PathEncoding path_child(path, move.getMove());
    const NtesukiResult result_child = record_child->getValueWithPath<A>(pass_left,
									 path_child);
    if (result_child.isFinal())
    {
      continue;
    }

    bool simulation_result;
    total_count++;
    CallSimulationDefense<NtesukiSimulationSearcher, T>
      helper(simulator, table, record_child, record_best,
	     pass_left, distance + 1, simulation_result, move.getMove());
    TRY_DFPN;
    ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, move.getMove(), helper);
    CATCH_DFPN;
    RETURN_ON_STOP;

    if (simulation_result)
    {
      success_count++;
      ntesuki_assert(record_child->getValueWithPath<A>(pass_left,
						       path_child).isCheckmateSuccess());
      move.setBySimulation();
      move.setCheckmateSuccess<A>(pass_left);
    }
  }
}

template <Player T>
void osl::ntesuki::NtesukiSearcher::
handleInterpose(NtesukiRecord* record,
		int distance,
		int pass_left)
{
  const Player A = PlayerTraits<T>::opponent;
  ntesuki_assert(T == state.getTurn());

  NtesukiMoveList moves;
  mg->generate<T>(state, moves);

  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    if (move_it->isInterpose() &&
	!move_it->isCheckmateSuccess<A>(pass_left))
    {
      NtesukiRecord *record_child = table.allocateWithMove(record,
							   distance + 1,
							   *move_it);
      if (record_child == 0)
      {
	*stop_flag = TableLimitReached;
	return;
      }
      ntesuki_assert(record_child);

      const PathEncoding path_child(path, move_it->getMove());
      if(record_child->getValueWithPath<A>(pass_left,
					   path_child).isFinal())
      {
	continue;
      }
      ntesuki_assert(record_child->getBestMove<A>(pass_left).isInvalid());
      
      NtesukiMoveList::iterator best_it = moves.begin();
      for (; best_it != moves.end(); ++best_it)
      {
	if (best_it->to() == move_it->to() &&
	    best_it->isCheckmateSuccess<A>(pass_left)) break;
      }
      if (best_it == moves.end())
      {
	continue;
      }
      const NtesukiRecord* record_best = table.findWithMove(record, *best_it);
      ntesuki_assert(record_best);

      bool simulation_result;
      CallSimulationDefense<NtesukiSimulationSearcher, T>
	helper(simulator, table, record_child, record_best,
	       pass_left, distance + 1, simulation_result, move_it->getMove());
      TRY_DFPN;
      ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, move_it->getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP;

      if (simulation_result)
      {
	move_it->setBySimulation();
	move_it->setCheckmateSuccess<A>(pass_left);
      }
      else if (record_child->getValue<A>(pass_left).isCheckmateFail())
      {
	break;
      }
    }
  }
}

/* ===================
 * defense
 */
template <Player T>
NtesukiResult osl::ntesuki::NtesukiSearcher::
defense(NtesukiRecord* record,
	const NtesukiRecord* oracle_attack,
	const NtesukiRecord* oracle_defense,
	unsigned int proof_limit, unsigned int disproof_limit,
	int pass_left, unsigned short distance,
	int gyakuoute_count,
	const Move last_move)
{
  const Player A = PlayerTraits<T>::opponent;
  const Player D = T;
  CountChildLock cclock(record, table);

  ntesuki_assert(T == state.getTurn());
  ntesuki_assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);
  ntesuki_assert (record->getValueAnd<A>(pass_left, path,
					 iwscheme, psscheme).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueAnd<A>(pass_left, path,
					 iwscheme, psscheme).disproof()
		  < disproof_limit);

  const bool under_attack = EffectUtil::isKingInCheck(T, state);
  
  ntesuki_assert(under_attack || (pass_left > 0));
  ntesuki_assert(!EffectUtil::isKingInCheck(A, state));

  ++node_count;
  RETURN_ON_STOP (record->getValueAnd<A>(pass_left, path,
					iwscheme, psscheme));

  ntesuki_assert(record);
  ntesuki_assert(!record->getValueWithPath<A>(pass_left, path).isFinal());
  ntesuki_assert(record->getBestMove<A>(pass_left).isInvalid());

  NtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ?
    distance : record->distance;

  /* Check if win by fixed searcher */
  TRY_DFPN;
  if (record->setUpNode<T>())
  {
    const NtesukiResult result_cur = record->getValueWithPath<A>(pass_left, path);
    if (result_cur.isCheckmateFail())
    {
      /* By fixed searcher */
      ++immediate_lose;
      RETURN (result_cur);
    }
    else if (result_cur.isFinal())
    {
      RETURN (result_cur);
    }
  }
  CATCH_DFPN;

  if (psscheme && pass_left > 0)
  {
    const NtesukiResult result_defender =
      record->getValueWithPath<D>(pass_left - 1, path);

    if (!result_defender.isFinal() &&
	result_defender.proof() + NtesukiRecord::inversion_cost < disproof_limit &&
	result_defender.disproof() < proof_limit)
    {
      NtesukiRecord::UnVisitLock unVisitLock(record);

      /* 反撃が成功した場合には，こちらの record の値も変わっているので
       * 帰り値は参照しない.
       */
      TRY_DFPN;
      attack<T>(record, NULL, NULL,
		disproof_limit, proof_limit,
		pass_left - 1, distance, gyakuoute_count, last_move);
      CATCH_DFPN;
      
      const NtesukiResult result_cur = record->getValueWithPath<A>(pass_left, path);

      if (result_cur.proof() >= proof_limit  ||
	  result_cur.disproof() >= disproof_limit)
      {
	RETURN (result_cur);
      }
    }
  }

  //make this an assertion
  const NtesukiResult result_cur = record->getValueWithPath<A>(pass_left, path);
  if ((result_cur.proof() >= proof_limit) ||
      (result_cur.disproof() >= disproof_limit))
  {
    RETURN (result_cur);
  }

  /* 受け手の生成
   */
  NtesukiMoveList moves;

  TRY_DFPN;
  record->generateMoves<T>(moves, last_move);
  CATCH_DFPN;

  if (moves.empty())
  {
    TRY_DFPN;
    record->setResult<A>(0, ProofDisproof::NoEscape(),
			 NtesukiMove::INVALID(), false);
    CATCH_DFPN;
    RETURN (ProofDisproof::NoEscape());
  }

  /* collect statistic information */
  ++defense_node_count;
  if (under_attack)
  {
    ++defense_node_under_attack_count;
  }
  defense_node_moves_count += moves.size();

  ntesuki_assert(!moves.empty());
  ntesuki_assert(record->getValueWithPath<A>(pass_left, path).isUnknown());

  /* IS 将棋の simulation */
  if (record->do_oracle_attack && oracle_attack)
  {
    record->do_oracle_attack = false;
    
    ntesuki_assert(ptt_uncle && !under_attack); // 本来は pass_left >= 1 か
    NtesukiMove pass(Move::PASS(T));
    
    NtesukiRecord *record_pass = table.allocateWithMove(record,
							distance + 1,
							pass);
    if (record_pass == 0)
    {
      *stop_flag = TableLimitReached;
      RETURN(result_cur);
    }
    ntesuki_assert(record_pass);

    if (record_pass->isVisited())
    {
      /* ループ発見 */
      record->setLoopWithPath<A>(pass_left, path);
      assert(record->isLoopWithPath<A>(pass_left, path));
      TRY_DFPN;
      record->setResult<A>(pass_left, NtesukiResult(1, 1),
			   NtesukiMove::INVALID(), false);
      CATCH_DFPN;
      NtesukiResult val = ProofDisproof::LoopDetection();
      RETURN (ProofDisproof::LoopDetection());
    }
    
    ntesuki_assert(record_pass);
    const PathEncoding path_pass(path, pass.getMove());
    const NtesukiResult result_pass = record_pass->getValueWithPath<A>(pass_left - 1,
								       path_pass);
    if (!result_pass.isFinal())
    {
      ++isshogi_attack_count;
      
      bool simulation_result;
      CallSimulationDefense<NtesukiSimulationSearcher, T>
	helper(simulator, table, record_pass, oracle_attack,
	       pass_left - 1, distance + 1, simulation_result, pass.getMove());
      TRY_DFPN;
      ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, pass.getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP (result_cur);
      
      if (simulation_result)
      {
	++isshogi_attack_success_count;
	ntesuki_assert(record_pass->getValueWithPath<A>(pass_left - 1,
							path_pass).isCheckmateSuccess());
	pass.setBySimulation();
	pass.setCheckmateSuccess<A>(pass_left);
	record->setNtesuki<A>(pass_left);
	
	if (ptt_invalid_defense)
	{
	  TRY_DFPN;
	  simulateSiblingsSuccess<T>(record, record_pass, pass_left, distance,
				     pass_success_count,
				     pass_count);
	  CATCH_DFPN;
	  RETURN_ON_STOP (result_cur);
	}
      }
    }
  }

  /* 受ける手の実行
   */
  bool read_interpose = record->readInterpose(pass_left);
  /* GCによって情報がかわっている可能性が
   * bool read_non_pass = record->isNtesuki<A>(pass_left);*/
  bool read_non_pass = under_attack;
  if (pass_left > 0)
  {
    NtesukiMove pass(Move::PASS(T));
    NtesukiRecord *record_pass = table.findWithMove(record, pass);
    if (record_pass)
    {
      read_non_pass = record_pass->getValue<A>(pass_left - 1).isCheckmateSuccess();
    }
  }
  if (under_attack) ntesuki_assert(read_non_pass);

  bool read_check_defense = record->readCheckDefense(pass_left);
  if (isscheme == NtesukiRecord::normal_is)
  {
    read_check_defense = true;
  }
  bool use_old = false;

 old_child_rejuvinated_defense:
 re_search_defense:
  for (;;)
  {
    /* min_disproof, sum_proof, selectChild を実行
     */
    unsigned int sum_proof = 0,	//for non-old children
      max_proof = 0;	//for old children
    unsigned int disproof_child = ProofDisproof::BigProofNumber,
      disproof_child2 = ProofDisproof::BigProofNumber,
      proof_child     = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    unsigned short min_old_child_age = SHRT_MAX;

    int average_cost = 0;
    int average_cost_count = 0;


    /* 手を選ぶ
     */
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isCheckmateSuccess<A>(pass_left)) continue;
      ntesuki_assert(!move.isCheckmateFail<A>(pass_left));

      if (delay_non_pass &&
	  !read_non_pass && !move.isPass())
      {
	//++sum_proof;
	continue;
      }
      
      if (delay_interpose &&
	  move.isInterpose() && !read_interpose) continue;

      if (move.isCheck() &&
	  !under_attack &&
	  !read_check_defense)
      {
	continue;
      }

      unsigned int proof = move.h_d_proof;
      unsigned int disproof = move.h_d_disproof;

      NtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	int pass_left_child = pass_left;
	if (move.isPass()) --pass_left_child;
	const PathEncoding path_child(path, move.getMove());
	NtesukiResult result_child;
	TRY_DFPN;
	result_child =
	  record_child->getValueOr<A>(pass_left_child, path_child,
				      iwscheme);
	CATCH_DFPN;
	
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  record->setLoopWithPath<A>(pass_left, path);
	  ntesuki_assert(record->isLoopWithPath<A>(pass_left, path));
	  TRY_DFPN;
	  record->setResult<A>(pass_left, NtesukiResult(1, 1),
			       NtesukiMove::INVALID(), false);
	  CATCH_DFPN;
	  NtesukiResult val = ProofDisproof::LoopDetection();
	  RETURN (ProofDisproof::LoopDetection());
	}

	proof    = result_child.proof();
	disproof = result_child.disproof();

	if (result_child.isCheckmateSuccess())//証明
	{
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  move.setCheckmateSuccess<A>(pass_left);
	  if (ptt_siblings_success && !move.isCheck())
	  {
	    TRY_DFPN;
	    simulateSiblingsSuccess<T>(record, record_child, pass_left, distance,
				       sibling_defense_success_count,
				       sibling_defense_count);
	    CATCH_DFPN;
	    RETURN_ON_STOP (result_cur);
	  }
	  //re search as simulation is done.
	  goto re_search_defense;
	}
	else if (result_child.isCheckmateFail())//反証
	{
	  if (move.isCheck() && read_check_defense)
	  {
	    ++disproof_by_inversion_count;
	  }
	  if (result_child == ProofDisproof::LoopDetection())
	  {
	    record->setLoopWithPath<A>(pass_left, path);
	    TRY_DFPN;
	    record->setResult<A>(pass_left, NtesukiResult(1, 1),
				 NtesukiMove::INVALID(), false);
	    CATCH_DFPN;
	    RETURN (ProofDisproof::LoopDetection());
	  }

	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<A>(pass_left);
	  TRY_DFPN;
	  record->setResult<A>(pass_left, result_child,
			       move, false);
	  CATCH_DFPN;
	  RETURN (result_child);
	}

	if (record_child->distance <= record->distance)
	{
	  min_old_child_age = std::min(record_child->distance,
				       min_old_child_age);
	  if (!use_old)
	  {
	    continue;
	  }
	}
	else if (use_old)
	{
	  use_old = false;
	  goto old_child_rejuvinated_defense;
	}
      }//has record


      /* Proof Disproof の調整はここで */

      average_cost += disproof;
      average_cost_count++;

      if (!use_old)
      {
#ifdef MAX_FOR_SPLIT
	if (record->is_split)
	{
	  sum_proof = std::max(proof, sum_proof);
	}
	else
	{
	  sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
					proof, sum_proof);
	}
#else
	sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
				      proof, sum_proof);
#endif
      }
      else
      {
	max_proof = std::max(proof, max_proof);
      }

      if (disproof < disproof_child)
      {
	best_move = &move;
	disproof_child2 = disproof_child;
	disproof_child = disproof;
 	proof_child = proof;
      }
      else if (disproof < disproof_child2)
      {
	disproof_child2 = disproof;
      }
    }//selectChild

    /* 選んだ手を吟味する
     */
    if (NULL == best_move)
    {
      if (!use_old)
      {
	use_old = true;
	continue;
      }

      if (delay_non_pass && read_non_pass == false)
      {
	ntesuki_assert(!under_attack);

	read_non_pass = true;
	use_old = false;
	record->setNtesuki<A>(pass_left);

	NtesukiMove move_pass = moves.front();
	ntesuki_assert(move_pass.isPass());

	if (ptt_invalid_defense)
	{
	  NtesukiRecord *record_pass = table.findWithMove(record, move_pass);
	  TRY_DFPN;
	  simulateSiblingsSuccess<T>(record, record_pass, pass_left, distance,
				     pass_success_count,
				     pass_count);
	  CATCH_DFPN;
	  RETURN_ON_STOP (result_cur);
	}
	continue;
      }

      if (delay_interpose &&
	  read_interpose == false)
      {
	read_interpose = true;
	use_old = false;
	record->setReadInterpose(pass_left);
	TRY_DFPN;
	handleInterpose<T>(record, distance, pass_left);
	CATCH_DFPN;
	RETURN_ON_STOP (result_cur);
	continue;
      }

      /* Handling inversions.
       *  - isscheme = tonshi -> 
       *  - isscheme = delay  -> 
       */
      if (isscheme == NtesukiRecord::no_is)
      {
	ntesuki_assert(read_check_defense == false);
      }
      else if (isscheme == NtesukiRecord::tonshi_is)
      {
	++proof_without_inversion_count;
	if (pass_left > 0)
	{
	  NtesukiResult result_defender =
	    record->getValueWithPath<D>(pass_left - 1, path);
	  if (!result_defender.isFinal())
	  {
	    /* to make sure not to come back here
	     */
	    record->setResult<A>(pass_left, ProofDisproof::Bottom(),
				 NtesukiMove::INVALID(), false);
	    const unsigned int read_node_limit_orig = read_node_limit;
	    int ratio = 1;
	    
	    if ((distance / 2) == 0)
	      ratio = 8;
	    else if ((distance / 2) == 1)
	      ratio = 2;
	    
	    read_node_limit = node_count + READ_ATTACK_BACK_LIMIT * ratio;
	    
	    NtesukiRecord::UnVisitLock unVisitLock(record);
	    TRY_DFPN;
	    result_defender = attack<T>(record, NULL, NULL,
					INITIAL_PROOF_LIMIT, INITIAL_PROOF_LIMIT,
					pass_left - 1, distance, 0, last_move);
	    CATCH_DFPN;
	    
	    if (result_defender.isCheckmateSuccess())
	    {
	      ++attack_back_count;
	    }
	    
	    read_node_limit = read_node_limit_orig;
	    RETURN_ON_STOP (result_cur);
	  }
	  
	  result_defender = record->getValueWithPath<A>(pass_left, path);
	  
	  if (result_defender.isFinal())
	  {
	    RETURN (result_defender);
	  }
	}
      }
      else if (isscheme ==  NtesukiRecord::delay_is)
      {
	if (read_check_defense == false)
	{
	  ++proof_without_inversion_count;
	  read_check_defense = true;
	  record->setReadCheckDefense(pass_left);
	  continue;
	}
      }
      else
      {
	ntesuki_assert(isscheme ==  NtesukiRecord::normal_is);
	ntesuki_assert(read_check_defense == true);
      }
      /* Handling inversions ends. */

      ++proof_AND_count;
      TRY_DFPN;
      record->setResult<A>(pass_left, ProofDisproof::Checkmate(),
			   NtesukiMove::INVALID(), false);
      CATCH_DFPN;
      RETURN (ProofDisproof::Checkmate());
    }
    ntesuki_assert(disproof_child != 0);

    if (use_old)
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }

    /* このノードの証明数・反証数を設定する
     */
    const NtesukiResult result_cur = ProofDisproof(sum_proof, disproof_child);
    record->setResult<A>(pass_left, result_cur,
			 NtesukiMove::INVALID(), false);
   
    /* 他を読む
     */
    if ((disproof_limit <= disproof_child) ||
	(proof_limit <= sum_proof))
    {
      ntesuki_assert(!result_cur.isFinal());
      RETURN (result_cur);
    }

    ntesuki_assert(proof_limit > sum_proof);// disproof_child
    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proof_limit, proof_child) - sum_proof;
    average_cost /= average_cost_count;
    const int step_cost = std::max(average_cost, 1);
    disproof_child = std::min(disproof_limit, disproof_child2 + step_cost);

    /* 手を試す
     */
    int pass_left_child = pass_left;
    if (best_move->isPass())
    {
      --pass_left_child;
    }
    NtesukiRecord *record_child =
      table.allocateWithMove(record, distance + 1, *best_move);
    if (record_child == 0)
    {
      *stop_flag = TableLimitReached;
      return result_cur;
    }
    ntesuki_assert(record_child);
    const PathEncoding path_child(path, best_move->getMove());
    ntesuki_assert(pass_left_child >= 0);
    NtesukiResult result_child = record_child->getValueWithPath<A>(pass_left_child,
								   path_child);
    if (!result_child.isFinal())
    {
      int gyakuoute_count_child = gyakuoute_count;
      if (best_move->isCheck())
      {
	++gyakuoute_count_child;
	if (ptt_uncle && !under_attack &&
	    delay_non_pass && read_non_pass)
	{
	  NtesukiMove& pass = moves.front();
	  ntesuki_assert(pass.isPass());

	  
	  oracle_attack = table.findWithMove(record, pass);
	  ntesuki_assert(oracle_attack);
	}
      }

      DefenseHelper<NtesukiSearcher, T> helper(this,
					       result_child,
					       record_child,
					       oracle_attack,
					       oracle_defense,
					       proof_child,
					       disproof_child,
					       pass_left_child,
					       distance + 1,
					       gyakuoute_count_child,
					       best_move->getMove());

      PlayMoveLock pml(moves_played, best_move->getMove());
      if (best_move->isPass())
      {
	NtesukiRecord::pass_count++;
      }
      TRY_DFPN;
      ApplyMoveWithPath<T>::doUndoMoveOrPass(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      if (best_move->isPass())
      {
	NtesukiRecord::pass_count--;
      }
      RETURN_ON_STOP (result_cur);

      if (record->getValueWithPath<A>(pass_left, path).isFinal())
      {
	RETURN (record->getValueWithPath<A>(pass_left, path));
      }
    }

    /* 結果を吟味する
     */
    if (result_child.isCheckmateFail())
    {
      if (best_move->isCheck() && read_check_defense)
      {
	++disproof_by_inversion_count;
      }
      if (result_child == ProofDisproof::LoopDetection())
      {
	record->setLoopWithPath<A>(pass_left, path);
	TRY_DFPN;
	record->setResult<A>(pass_left, NtesukiResult(1, 1),
			     NtesukiMove::INVALID(), false);
	CATCH_DFPN;
	RETURN (result_child);
      }

      best_move->setCheckmateFail<A>(pass_left);
      TRY_DFPN;
      record->setResult<A>(pass_left, result_child,
			   *best_move, false);
      CATCH_DFPN;
      RETURN (result_child);
    }
    else if (result_child.isCheckmateSuccess())
    {
      best_move->setCheckmateSuccess<A>(pass_left);
      NtesukiRecord *best_record = table.findWithMove(record, *best_move);
      if ((ptt_invalid_defense && best_move->isPass()) ||
	  (ptt_siblings_success && !best_move->isCheck())
	  )
      {
	TRY_DFPN;
	simulateSiblingsSuccess<T>(record, best_record, pass_left, distance,
				   sibling_defense_success_count,
				   sibling_defense_count);
	CATCH_DFPN;
	RETURN_ON_STOP (result_cur);
      }
    }
  }//for(;;)
}

template <Player A>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  NtesukiRecord::pass_count = 0;
  const Player D = PlayerTraits<A>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  NtesukiRecord *record = table.allocateRoot(key, PieceStand(WHITE, state),
					     0, &state);
  ntesuki_assert(record);
  passLimit = max_pass - 1;

  NtesukiResult result;
  if (A == state.getTurn())
  {
    const Player T = A;
    result = attack<T>(record, NULL, NULL,
		       INITIAL_PROOF_LIMIT,
		       INITIAL_DISPROOF_LIMIT,
		       passLimit, 0, 0, Move::INVALID());
  }
  else//A != turn
  {
    const Player T = D;
    if (0 == passLimit &&
	!EffectUtil::isKingInCheck(D, state))
    {
      if (verbose) std::cerr << "No Check" << std::endl;
      return NtesukiNotFound;
    }
    else
    {
      result = defense<T>(record, NULL, NULL,
			  INITIAL_PROOF_LIMIT,
			  INITIAL_DISPROOF_LIMIT,
			  passLimit,
			  0, 0, Move::INVALID());
    }
  }

  if (node_count > read_node_limit || *stop_flag)
  {
    if (verbose) std::cerr << "Limit Reached\t" << result << std::endl;
    return ReadLimitReached;
  }
  else
  {
    if (verbose) std::cerr << "result:\t" << result << std::endl;
    if (result.isCheckmateSuccess())
    {
      for (unsigned int i = 0; i <= passLimit; ++i)
      {
	if (record->getValue<A>(i).isCheckmateSuccess())
	{
	  return i;
	}
      }
    }
  }
  
  ntesuki_assert(result.isCheckmateFail());
  return NtesukiNotFound;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
