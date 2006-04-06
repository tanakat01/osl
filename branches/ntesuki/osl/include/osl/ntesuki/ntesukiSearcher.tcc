/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"
#include "enhancements.h"

using namespace osl;
using namespace osl::ntesuki;

#ifndef NDEBUG
#define RETURN(val) \
  ntesuki_assert(table.isConsistent<attacker>(record, state));\
  if (record->getValueWithPath<attacker>(pass_left, path).proof() == 0)\
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValueWithPath<attacker>(pass_left, path).disproof() == 0)\
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).proof() > ProofDisproof::PROOF_LIMIT);\
  ntesuki_assert(val.isFinal() == record->getValueWithPath<attacker>(pass_left, path).isFinal());\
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

/* ===================
 *  Attack helper
 */
template <class Search,Player P>
class 
osl::ntesuki::NtesukiSearcher::
AttackHelper
{
  unsigned int proof_limit, disproof_limit, pass_left;
  Search* searcher;
  PdNtesukiResult& result;
  PdNtesukiRecord* record;
  const PdNtesukiRecord* oracle_attack;
  const PdNtesukiRecord* oracle_defense;
  int distance;
  int gyakuoute_count;
public:
  AttackHelper(Search* searcher,
	       PdNtesukiResult& result,
	       PdNtesukiRecord* record,
	       const PdNtesukiRecord* oracle_attack,
	       const PdNtesukiRecord* oracle_defense,
	       unsigned int proof_limit,
	       unsigned int disproof_limit,
	       unsigned int pass_left,
	       int distance,
	       int gyakuoute_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left),
      searcher(searcher),  result(result), record(record),
      oracle_attack(oracle_attack), oracle_defense(oracle_defense),
      distance(distance), gyakuoute_count(gyakuoute_count)
  {
  }
	
  void operator()(Position last_to)
  {
    result = (*searcher).template defense<PlayerTraits<P>::opponent>
      (record, oracle_attack, oracle_defense,
       proof_limit, disproof_limit, pass_left,
       distance, gyakuoute_count);
  }
}; // AttackHelper

/* ===================
 *  Call Simulation Attack
 */
template <class Search,Player P>
class 
osl::ntesuki::NtesukiSearcher::
CallSimulationAttack
{
  Search &simulator;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationAttack(Search& simulator,
		       PdNtesukiRecord *record,
		       const PdNtesukiRecord *record_orig,
		       unsigned int pass_left,
		       int distance,
		       bool& simulation_result)
    : simulator(simulator),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position last_to)
  {
    simulation_result = simulator.template
      startFromDefenseDisproof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, last_to);
  }
}; // Call Simulation Attack

/* ===================
  *  Defense helper
  */
template <class Search,Player P>
class
osl::ntesuki::NtesukiSearcher::
DefenseHelper
{
  unsigned int proof_limit, disproof_limit, pass_left;
  Search* searcher;
  PdNtesukiResult& result;
  PdNtesukiRecord* record;
  const PdNtesukiRecord* oracle_attack;
  const PdNtesukiRecord* oracle_defense;

  int distance;
  int gyakuoute_count;
public:
  DefenseHelper(Search* searcher,
		PdNtesukiResult& result,
		PdNtesukiRecord* record,
		const PdNtesukiRecord* oracle_attack,
		const PdNtesukiRecord* oracle_defense,
		unsigned int proof_limit,
		unsigned int disproof_limit,
		unsigned int pass_left,
		int distance,
		int gyakuoute_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left), searcher(searcher), result(result), record(record),
      oracle_attack(oracle_attack), oracle_defense(oracle_defense),
      distance(distance), gyakuoute_count(gyakuoute_count)
  {
  }

  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (record, oracle_attack, oracle_defense,
       proof_limit, disproof_limit,
       pass_left, distance, gyakuoute_count);
  }
};// DefenseHelper

/* ===================
 *  Call Simulation Defense
 */
template <class Search,Player P>
class 
osl::ntesuki::NtesukiSearcher::
CallSimulationDefense
{
  Search &simulator;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationDefense(Search& simulator,
			PdNtesukiRecord *record,
			const PdNtesukiRecord *record_orig,
			unsigned int pass_left,
			int distance,
			bool& simulation_result)
    : simulator(simulator),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position last_to)
  {
    simulation_result = simulator.template
      startFromAttackProof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance);
  }
}; // Call Simulation Defense

template <Player P>
void osl::ntesuki::NtesukiSearcher::
simulateSiblingsFail(PdNtesukiRecord *record,
		     PdNtesukiRecord *record_best,
		     int pass_left,
		     unsigned short distance,
		     unsigned int& success_count,
		     unsigned int& total_count)
{
  const Player attacker = P;
  ntesuki_assert(record_best);
#ifndef GHI_WORKAROUND
  ntesuki_assert(record_best->getValue<attacker>(pass_left).isCheckmateFail());
#endif

  NtesukiMoveList& moves = record->moves;
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    NtesukiMove& move = *move_it;
    PdNtesukiRecord *record_child = table.allocateWithMove(record,
							   distance + 1,
							   move);
    if (record_child == record_best) continue;
    if (record_child->isVisited()) continue;
    if (move.isCheckmateFail<attacker>(pass_left)) continue;

    ntesuki_assert(record_child);
    const PathEncoding path_child(path, move.getMove());
    const PdNtesukiResult result_child = record_child->getValueWithPath<attacker>(pass_left,
										  path_child);
    if (result_child.isFinal())
    {
      continue;
    }

    bool simulation_result;
    total_count++;
    CallSimulationAttack<NtesukiSimulationSearcher, P>
      helper(simulator, record_child, record_best,
	     pass_left, distance + 1, simulation_result);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
    CATCH_DFPN;
    RETURN_ON_STOP;

    if (simulation_result)
    {
      success_count++;
      ntesuki_assert(record_child->getValueWithPath<attacker>(pass_left,
							      path_child).isCheckmateFail());
      TRY_DFPN;
      move.setBySimulation();
      move.setCheckmateFail<attacker>(pass_left);
      CATCH_DFPN;
    }
  }
}

/* note that proof & disproof are swapped for the child and this node
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
removeSlowAttack(PdNtesukiRecord* record,
		 const PdNtesukiRecord* oracle_defense,
		 unsigned short distance,
		 unsigned int proof_limit,
		 unsigned int disproof_limit,
		 int pass_left)
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;

  PdNtesukiRecord* record_pass = table.allocatePass<P>(record, distance);
  const PathEncoding path_child(path, Move::PASS(P));
  const PdNtesukiResult result_pass = record_pass->getValueWithPath<defender>(pass_left - 1,
									      path_child);

  if (result_pass.proof() >= disproof_limit ||
      result_pass.disproof() >= proof_limit)
  {
    return;
  }

  if (record_pass->isVisited())
  {
    return;
  } 

#ifdef ISSHOGI_PROPAGATE_ORACLE_DEFENSE
  if (oracle_defense &&
      !record->hasTriedPropagatedOracle<attacker>(pass_left))
  {
    record->triedPropagatedOracle<attacker>(pass_left);

    PdNtesukiRecord* record_pass = table.allocatePass<P>(record, distance);
    ntesuki_assert(record_pass);
    const PathEncoding path_pass(path, Move::PASS(P));
    if(!record_pass->getValueWithPath<attacker>(pass_left - 1,
						path_pass).isFinal())
    {
      isshogi_defense_count++;
      bool simulation_result;
      CallSimulationDefense<NtesukiSimulationSearcher, P>
	helper(simulator, record_pass, oracle_defense,
	       pass_left - 1, distance + 1, simulation_result);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, Move::PASS(P), helper);
      CATCH_DFPN;
      RETURN_ON_STOP;

      if (simulation_result)
      {
	isshogi_defense_success_count++;
      }
    }
  }
  else
  {
  }
#endif
  PdNtesukiResult defense_result;
  DefenseHelper<NtesukiSearcher, P>helper(this,
					  defense_result,
					  record_pass,
					  NULL,
					  NULL,
					  disproof_limit,
					  proof_limit,
					  pass_left - 1,
					  distance + 1,
					  0);
  TRY_DFPN;
  ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, Move::PASS(P), helper);
  CATCH_DFPN;
  RETURN_ON_STOP;
    
  if (defense_result.isCheckmateSuccess())
  {
    record->setNtesuki<defender>(pass_left);
    //the first time we succeeded a pass
    for (NtesukiMoveList::iterator move_it = record->moves.begin();
	 move_it != record->moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      PdNtesukiRecord *record_child = table.allocateWithMove(record,
							     distance + 1,
							     move);
      //if win should return
      const PathEncoding path_pass(path, Move::PASS(P));
      if (record_child->getValueWithPath<attacker>(pass_left,
						   path_pass).isFinal())
      {
	continue;
      }

      bool simulation_result;
      pass_attack_count++;
      CallSimulationDefense<NtesukiSimulationSearcher, P>
	helper(simulator, record_child, record_pass,
	       pass_left, distance + 1, simulation_result);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP;
      
      if (simulation_result)
      {
	pass_attack_success_count++;
	move.setBySimulation();
	move.setCheckmateFail<attacker>(pass_left);
      }
    }
  }
}


template <osl::Player attacker>
static const osl::ntesuki::PdNtesukiRecord *
attack_get_oracle(const osl::ntesuki::NtesukiMove* best_move,
		  int pass_left,
		  const osl::ntesuki::PdNtesukiRecord *record_pass,
		  const osl::ntesuki::PdNtesukiRecord *oracle_defense)
{
  if (!best_move->isCheck())
  {
    return NULL;
  }

  if (pass_left > 0 &&
      record_pass &&
      record_pass->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    return record_pass;
  }

  return oracle_defense;
}

/* ===================
 * Attack
 */
template <Player P>
PdNtesukiResult osl::ntesuki::NtesukiSearcher::
attack(PdNtesukiRecord* record,
       const PdNtesukiRecord* oracle_attack,
       const PdNtesukiRecord* oracle_defense,
       unsigned int proof_limit, unsigned int disproof_limit,
       const int pass_left, unsigned short distance,
       int gyakuoute_count)
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(!EffectUtil::isKingInCheck(defender, state));
  ntesuki_assert(proof_limit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);


  ++node_count;
  RETURN_ON_STOP ProofDisproof::NoCheckmate();

  ntesuki_assert (record->getValueAnd<attacker>(pass_left, path).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueAnd<attacker>(pass_left, path).disproof()
		  < disproof_limit);
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(record, state));
  
  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = std::min(distance, record->distance);

  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);

  /* If we want to iterate on attacker, this would be a nice place.
   */
  
#ifdef ITERATIVE_WIDENING
  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path);
    PdNtesukiResult result_st = record->getValueWithPath<attacker>(pass_left - 1, path);
# ifdef PN_BASED_WIDENING
    if (result_st.proof() < proof_limit &&
	result_st.disproof() < disproof_limit &&
	result_st.proof() < result_cur.proof())
    {
      unsigned int proof_limit_child =
	std::min(proof_limit, result_cur.proof() + NTESUKI_READ_ONE_MOVE);
      PdNtesukiRecord::UnVisitLock unVisitLock(record);

      TRY_DFPN;      
      attack<P>(record, NULL, NULL,
		proof_limit_child, disproof_limit,
		pass_left - 1, distance, gyakuoute_count);
      
      CATCH_DFPN;
      RETURN_ON_STOP ProofDisproof::NoCheckmate();
    }
# else
    /* 少ないλが確定するまで，そちらをサーチ.
     */
    if (result_st.proof()  < proof_limit  &&
	result_st.disproof()  < disproof_limit)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);

      TRY_DFPN;
      result_st = attack<P>(record, NULL, NULL,
			    proof_limit, disproof_limit,
			    pass_left - 1, distance, gyakuoute_count);
      CATCH_DFPN;
      RETURN_ON_STOP ProofDisproof::NoCheckmate();

      if (result_st.isCheckmateSuccess())
      {
	ntesuki_assert(record->getValueWithPath<attacker>(pass_left,
							  path).isCheckmateSuccess());
	RETURN result_st;
      }
      else if (!result_st.isCheckmateFail())
      {
	record->setResult<attacker>(pass_left, result_st,
				    NULL, NULL, false,
				    NULL, &state);
	RETURN result_st;
      }
    }
    else if (!result_st.isCheckmateFail())
    {
      record->setResult<attacker>(pass_left, result_st,
				  NULL, NULL, false,
				  NULL, &state);
      RETURN result_st;
    }
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left - 1,
						      path).isCheckmateFail());
# endif
  }
#endif
  
  const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path);
  if ((result_cur.proof() >= proof_limit) ||
      (result_cur.disproof() >= disproof_limit))
  {
    RETURN(result_cur);
  }

  /* 攻め手の生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, mg);
    CATCH_DFPN;

    const PdNtesukiResult result_imm = record->getValueWithPath<attacker>(pass_left, path);
    if (result_imm.isCheckmateSuccess())
    {
      /* By fixed searcher */
      ++immediate_win;
      RETURN(result_imm);
    }
    else if (result_imm.isCheckmateFail() && pass_left == 0)
    {
      RETURN (result_imm);
    }

    /* 攻め手がなくなる→失敗 */
    if (record->moves.empty())
    {
      TRY_DFPN;
      // set win for the defender
      record->setResult<defender>(0, ProofDisproof::NoEscape(),
				  NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN (ProofDisproof::NoCheckmate());
    }
  }
  NtesukiMoveList& moves = record->moves;

#ifdef PASS_ON_ATTACK
  /* PASS をしてみて，相手から速い攻めがないか調べる
   */
  if (!EffectUtil::isKingInCheck(P, state) &&
      pass_left > 0 &&
      !record->isNtesuki<defender>(pass_left))
  {
    PdNtesukiRecord *record_pass = table.allocatePass<P>(record, distance);
    const PathEncoding path_pass(path, Move::PASS(P));
    if (!record_pass->getValueWithPath<defender>(pass_left - 1, path_pass).isFinal())
    {
      unsigned int proof_limit_child = std::min(proof_limit, result_cur.proof());
      unsigned int disproof_limit_child = std::min(disproof_limit, result_cur.disproof());
      removeSlowAttack<P>(record, oracle_defense, distance,
			  proof_limit_child, disproof_limit_child,
			  pass_left);
    }
  }//PASS
#endif

  ntesuki_assert(!moves.empty());
  ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).proof() != 0);
  ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).disproof() != 0);

  /* 攻める手の実行
   */
#ifdef DELAY_NOPROMOTE
  bool read_nopromote = false;
#endif
  for (;;)
  {
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).proof() != 0);
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).disproof() != 0);
    unsigned int sum_disproof = 0,	//for non-old children
      max_disproof = 0;	//for old children
    unsigned int proof_child = ProofDisproof::BigProofNumber,
      proof_child2   = ProofDisproof::BigProofNumber,
      disproof_child = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    bool all_old = true;
    bool loop = false;
    bool pawn_checkmate = false;
    unsigned short min_old_child_age = SHRT_MAX;

    /* 手を選ぶ
     */
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      pawn_checkmate |= move.isPawnDropCheckmate();

      if (move.isCheckmateFail<attacker>(pass_left)) continue;
      if (!move.isCheck() && 0 == pass_left) continue;
#ifdef DELAY_NOPROMOTE
      if (!read_nopromote && move.isNoPromote()) continue;
#endif
#ifdef READ_ATTACK_MOVES_ONLY
      if (!move.isAttack()) continue;
#endif

      unsigned int proof = move.h_proof;
      unsigned int disproof = move.h_disproof;

      bool is_old = false;
      //bool is_ntesuki = false;
      PdNtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	//is_ntesuki = record_child->isNtesuki<attacker>(pass_left);
	assert(move.getRecord());
	if (record_child->isVisited())
	{
 	  /* ループ発見 */
	  /* defender の方からの王手千日手の可能性アリ
	   */
	  loop = true;
	  continue;
	}

	const PathEncoding path_child(path, move.getMove());
	const PdNtesukiResult result_child =
	  record_child->getValueOr<attacker>(pass_left, path_child);
	proof = result_child.proof();
	disproof = result_child.disproof();

	if (0 == disproof)//不詰み / no brinkmate
	{
	  if (result_child == ProofDisproof::LoopDetection())
	  {
	    loop = true;
	    continue;
	  }
	  if (record_child->getValueWithPath<attacker>(pass_left, path_child) ==
	      ProofDisproof::PawnCheckmate())
	  {
	    move.setPawnDropCheckmate();
	    pawn_checkmate = true;
	  }

	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<attacker>(pass_left);
#ifdef SIMULATE_SIBLINGS_FAIL
	  if (!move.isCheck() &&
	  result_child != ProofDisproof::LoopDetection())
	  {
	    TRY_DFPN;
	    simulateSiblingsFail<P>(record, record_child, pass_left, distance,
				    sibling_attack_success_count,
				    sibling_attack_count);
	    CATCH_DFPN;
	    return ProofDisproof(1, 1);
	  }
#endif
	  continue;
	}
	else if (0 == proof)//詰み / brinkmate
	{
	  if (record_child->getValueWithPath<attacker>(pass_left, path_child).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail<attacker>(pass_left);
	    pawn_checkmate = true;
	    continue;
	  }
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  move.setCheckmateSuccess<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, ProofDisproof::Checkmate(), &move, NULL, false);
	  CATCH_DFPN;
	  RETURN (ProofDisproof::Checkmate());
	}

	assert(INITIAL_DISPROOF_LIMIT <= disproof ^ proof != 0);
	is_old = (record_child->distance <= record->distance);
      }
    
      /* Proof Disproof の調整はここで */
      proof += move.c_proof;
      disproof += move.c_disproof;

      if (!is_old)
      {
	sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					 disproof, sum_disproof);
	all_old = false;
      }
      else
      {
	move.setToOld();
	max_disproof = std::max(disproof, max_disproof);
	
	assert(disproof != 0);
	min_old_child_age = std::min(record_child->distance, min_old_child_age);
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
#ifdef DELAY_NOPROMOTE
      /* 
       */
      if (!read_nopromote && (pass_left > 0 || pawn_checkmate))
      {
	read_nopromote = true;
	continue;
      }
#endif
      ntesuki_assert(proof_child == ProofDisproof::BigProofNumber);

      if (pawn_checkmate)/* 打歩詰めがあった */
      {
#ifdef DELAY_NOPROMOTE
	assert(read_nopromote);
#endif
	TRY_DFPN;
	record->setResult<attacker>(pass_left, ProofDisproof::PawnCheckmate(), NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
	RETURN (ProofDisproof::PawnCheckmate());
      }
      // pawn checkmate and loop??
      else if (loop) /* ループがあった */
      {
#ifdef GHI_WORKAROUND
	record->loop_path_list[pass_left].push_front(path);
	TRY_DFPN;
	record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
	CATCH_DFPN;
#else
	TRY_DFPN;
	record->setResult<attacker>(pass_left, ProofDisproof::LoopDetection(), NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
#endif
	RETURN (ProofDisproof::LoopDetection());
      }
      else /* 全ての手が普通に反証された */
      {
	TRY_DFPN;
	record->setResult<attacker>(pass_left, ProofDisproof::NoCheckmate(), NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
	RETURN (ProofDisproof::NoCheckmate());
      }
    }

    ntesuki_assert(proof_child != 0);
    ntesuki_assert(sum_disproof < ProofDisproof::DISPROOF_LIMIT);

    /* we only have older children
     *  We might have to re-search
     */
    if (all_old)
    {
      sum_disproof = max_disproof;
      record->distance = min_old_child_age;
    }

    ntesuki_assert(sum_disproof != 0);
    ntesuki_assert(proof_child < ProofDisproof::PROOF_LIMIT);

    /* このノードの証明数・反証数を設定する
     */
    const PdNtesukiResult result_cur(proof_child, sum_disproof);
    record->setResult<attacker>(pass_left, result_cur,
				NULL, NULL, false);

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
    proof_child = std::min(proof_limit, proof_child2 + NTESUKI_READ_ONE_MOVE);
    ntesuki_assert(disproof_limit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproof_limit, disproof_child) - sum_disproof;

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, *best_move);
    ntesuki_assert(record_child);
    ntesuki_assert(best_move->getRecord());

    const PathEncoding path_child(path, best_move->getMove());
    PdNtesukiResult result_child = record_child->getValueWithPath<attacker>(pass_left,
									    path_child);
    if (!result_child.isFinal())
    {
      const PdNtesukiRecord *oracle_defense_child = attack_get_oracle<attacker>(best_move, pass_left,
										record->getPass(), oracle_defense);

      AttackHelper<NtesukiSearcher, P> helper(this,
					      result_child,
					      record_child,
					      oracle_attack,
					      oracle_defense_child,
					      proof_child,
					      disproof_child,
					      pass_left,
					      distance + 1,
					      gyakuoute_count);
      PlayMoveLock pml(moves_played, best_move->getMove());
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP ProofDisproof::NoCheckmate();

      const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path_child);
      if (result_cur.isFinal())
      {
	RETURN (result_cur);
      }
    }

    if (result_child.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      best_move->setCheckmateFail<attacker>(pass_left);
    }
    else if (result_child.isCheckmateSuccess())
    {
#ifndef GHI_WORKAROUND
      ntesuki_assert(record_child->getValue<attacker>(pass_left).isCheckmateSuccess());
#endif

      ntesuki_assert(best_move->getRecord());
      best_move->setCheckmateSuccess<attacker>(pass_left);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, ProofDisproof::Checkmate(),
				  best_move, NULL, false);
      CATCH_DFPN;
      RETURN (ProofDisproof::Checkmate());
    }
    else if (result_child.isCheckmateFail())
    {
#ifdef GHI_WORKAROUND
      if (result_child != ProofDisproof::LoopDetection())
      {
	best_move->setCheckmateFail<attacker>(pass_left);
      }
#else
      ntesuki_assert(record_child->getValue<attacker>(pass_left).isCheckmateFail());
      best_move->setCheckmateFail<attacker>(pass_left);
#endif

      if (result_child == ProofDisproof::PawnCheckmate())
      {
	best_move->setPawnDropCheckmate();
      }
#ifdef SIMULATE_SIBLINGS_FAIL
      if (!best_move->isCheck() &&
	  result_child != ProofDisproof::LoopDetection())
      {
	TRY_DFPN;
	simulateSiblingsFail<P>(record, record_child, pass_left, distance,
				sibling_attack_success_count,
				sibling_attack_count);
	CATCH_DFPN;
      }
#endif
    }
    ntesuki_assert(table.isConsistent<attacker>(record, state));
  }//for(;;)
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
simulateSiblingsSuccess(PdNtesukiRecord *record,
			PdNtesukiRecord *record_best,
			int pass_left,
			unsigned short distance,
			unsigned int& success_count,
			unsigned int& total_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record_best);
  ntesuki_assert(record_best->getValue<attacker>(pass_left).isCheckmateSuccess());

  NtesukiMoveList& moves = record->moves;
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    NtesukiMove& move = *move_it;
    PdNtesukiRecord *record_child = table.allocateWithMove(record,
							   distance + 1,
							   move);
    if (record_child == record_best) continue;
    if (record_child->isVisited()) continue;
    
    ntesuki_assert(record_child);
    const PathEncoding path_child(path, move.getMove());
    const PdNtesukiResult result_child = record_child->getValueWithPath<attacker>(pass_left,
										  path_child);
    if (result_child.isFinal())
    {
      continue;
    }

    bool simulation_result;
    total_count++;
    CallSimulationDefense<NtesukiSimulationSearcher, P>
      helper(simulator, record_child, record_best,
	     pass_left, distance + 1, simulation_result);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
    CATCH_DFPN;
    RETURN_ON_STOP;

    if (simulation_result)
    {
      success_count++;
      ntesuki_assert(record_child->getValueWithPath<attacker>(pass_left,
							      path_child).isCheckmateSuccess());
      move.setBySimulation();
      move.setCheckmateSuccess<attacker>(pass_left);
    }
  }
}

template <Player P>
bool osl::ntesuki::NtesukiSearcher::
verifyNtesuki(PdNtesukiRecord* record,
	      unsigned short distance,
	      unsigned int proof_limit,
	      unsigned int disproof_limit,
	      int pass_left)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert (pass_left > 0);

  PdNtesukiRecord* record_pass = table.allocatePass<P>(record, distance);
  const PathEncoding path_pass(path, Move::PASS(P));
  PdNtesukiResult result_st = record_pass->getValueWithPath<attacker>(pass_left - 1,
								      path_pass);

  if (record_pass->isVisited())
  {
    ++blockByPass;
#ifdef GHI_WORKAROUND
    record->loop_path_list[pass_left].push_front(path);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
    CATCH_DFPN;
#else
    TRY_DFPN;
    record->setResult<attacker>(pass_left, ProofDisproof::LoopDetection(), NULL, NULL, false);
    CATCH_DFPN;
#endif
    return false;
  }

  if (result_st.isUnknown() &&
      (result_st.proof() >= proof_limit ||
       result_st.disproof() >= disproof_limit))
  {
    //既に十分読んでいる
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result_st, NULL, NULL, false);
    CATCH_DFPN;
  }
  else if (result_st.isUnknown())
  {
    ntesuki_assert(!result_st.isFinal());
    DefenseHelper<NtesukiSearcher, P> helper(this, result_st,
					     record_pass, NULL, NULL,
					     proof_limit, disproof_limit,
					     pass_left - 1, distance + 1, 0);
    
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, Move::PASS(P), helper);
    CATCH_DFPN;
    RETURN_ON_STOP false;
  }

  if (result_st.isCheckmateSuccess())
  {
    //the first time we succeeded a pass
    TRY_DFPN;
    record->setNtesuki<attacker>(pass_left);
    CATCH_DFPN;

#ifdef PASS_SIMULATION
    TRY_DFPN;
    simulateSiblingsSuccess<P>(record, record_pass,
			       pass_left, distance,
			       pass_success_count,
			       pass_count);
    CATCH_DFPN;
    RETURN_ON_STOP false;
#endif
    return true;
  }
#ifdef GHI_WORKAROUND
  else if (result_st == ProofDisproof::LoopDetection())
  {
    record->loop_path_list[pass_left].push_front(path);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1),
				NULL, NULL, false);
    CATCH_DFPN;
    return false;
  }
#endif
  else if (result_st.isCheckmateFail())
  {
    ++blockByPass;
  }

  TRY_DFPN;
  record->setResult<attacker>(pass_left, result_st, NULL, NULL, false);
  CATCH_DFPN;
  return false;
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
handleInterpose(PdNtesukiRecord* record,
		int distance,
		int pass_left)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(P == state.getTurn());

  for (NtesukiMoveList::iterator move_it = record->moves.begin();
       move_it != record->moves.end(); ++move_it)
  {
    if (move_it->isInterpose() &&
	!move_it->isCheckmateSuccess<attacker>(pass_left))
    {
      PdNtesukiRecord *record_child = table.allocateWithMove(record,
							     distance + 1,
							     *move_it);
      const PathEncoding path_child(path, move_it->getMove());
      
      if(record_child->getValueWithPath<attacker>(pass_left,
						  path_child).isFinal())
      {
	continue;
      }
      ntesuki_assert(record_child->getBestMove<attacker>(pass_left) == NULL);
      
      NtesukiMoveList::iterator best_it = record->moves.begin();
      for (; best_it != record->moves.end(); ++best_it)
      {
	if (best_it->to() == move_it->to() &&
	    best_it->isCheckmateSuccess<attacker>(pass_left)) break;
      }
      if (best_it == record->moves.end())
      {
	continue;
      }
      const PdNtesukiRecord *record_best = best_it->getRecord();
      ntesuki_assert(record_best);

      bool simulation_result;
      CallSimulationDefense<NtesukiSimulationSearcher, P>
	helper(simulator, record_child, record_best,
	       pass_left, distance + 1, simulation_result);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move_it->getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP;

      if (simulation_result)
      {
	move_it->setBySimulation();
	move_it->setCheckmateSuccess<attacker>(pass_left);
      }
      else if (record_child->getValue<attacker>(pass_left).isCheckmateFail())
      {
	break;
      }
    }
  }
}

/* ===================
 * defense
 */
template <Player P>
PdNtesukiResult osl::ntesuki::NtesukiSearcher::
defense(PdNtesukiRecord* record,
	const PdNtesukiRecord* oracle_attack,
	const PdNtesukiRecord* oracle_defense,
	unsigned int proof_limit, unsigned int disproof_limit,
	int pass_left, unsigned short distance,
	int gyakuoute_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
#ifdef DUAL_LAMBDA
  const Player defender = P;
#else
# ifdef READ_ATTACK_BACK_LIMIT
  const Player defender = P;
# endif
#endif

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);
  ntesuki_assert (record->getValueOr<attacker>(pass_left, path).proof()
		  < proof_limit);
  ntesuki_assert (record->getValueOr<attacker>(pass_left, path).disproof()
		  < disproof_limit);

  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  
  ntesuki_assert(under_attack || (pass_left > 0));
  ntesuki_assert(!EffectUtil::isKingInCheck(attacker, state));

  ++node_count;
  RETURN_ON_STOP ProofDisproof::NoCheckmate();

  ntesuki_assert(record);
  ntesuki_assert(!record->getValueWithPath<attacker>(pass_left, path).isFinal());
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(record, state));

  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ?
    distance : record->distance;

#ifdef DUAL_LAMBDA
  if (pass_left > 0)
  {
    const PdNtesukiResult result_defender =
      record->getValueWithPath<defender>(pass_left - 1, path);

    if (result_defender.proof() < disproof_limit &&
	result_defender.disproof() < proof_limit)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);

      /* 反撃が成功した場合には，こちらの record の値も変わっているので
       * 帰り値は参照しない.
       */
      //!!! ノード数制限をかけられるようにする？ !!!
      //!!! ノード数と PN/DN どっちが良い？ !!!
      TRY_DFPN;
      attack<P>(record, NULL, NULL,
		disproof_limit, proof_limit,
		pass_left - 1, distance, gyakuoute_count);
      CATCH_DFPN;

      const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path);

      if (result_cur.proof() >= proof_limit  ||
	  result_cur.disproof() >= disproof_limit)
      {
	RETURN (result_cur);
      }
    }
  }
#endif

  //make this an assertion
  const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path);
  if ((result_cur.proof() >= proof_limit) ||
      (result_cur.disproof() >= disproof_limit))
  {
    RETURN (result_cur);
  }

  /* 受け手の生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpDefenseNode<P>(state, mg);
    CATCH_DFPN;
    
    const PdNtesukiResult result_cur = record->getValueWithPath<attacker>(pass_left, path);
    if (result_cur.isCheckmateFail())
    {
      /* By fixed searcher */
      ++immediate_lose;
      RETURN (result_cur);
    }
    else if (record->moves.empty())
    {
      TRY_DFPN;
      record->setResult<attacker>(pass_left, ProofDisproof::NoEscape(),
				  NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN (ProofDisproof::NoEscape());
    }
    else if (result_cur.isFinal())//will this happen?
    {
      RETURN (result_cur);
    }
  }
  NtesukiMoveList& moves = record->moves;
  ntesuki_assert(!moves.empty());
  ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).isUnknown());

  /* PASS */
  if (!record->isNtesuki<attacker>(pass_left) &&
      !under_attack)
  {
    TRY_DFPN;
    if (!verifyNtesuki<P>(record, distance,
			 proof_limit,
			 disproof_limit,
			 pass_left))
    {
      RETURN (record->getValueWithPath<attacker>(pass_left, path));
    }
    CATCH_DFPN;
    
    if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
    {
      RETURN (record->getValueWithPath<attacker>(pass_left, path));
    }    
  }

  /* 受ける手の実行
   */
#ifdef DELAY_INTERPOSE
  bool read_interpose = record->readInterpose(pass_left);
#endif
#ifdef DELAY_CHECK_DEFENSE
  bool read_check_defense = record->readCheckDefense(pass_left);
#endif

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
#ifdef DELAY_CHECK_DEFENSE
    unsigned int delayed_check_count = 0;
#endif

    /* 手を選ぶ
     */
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isCheckmateSuccess<attacker>(pass_left)) continue;
      ntesuki_assert(!move.isCheckmateFail<attacker>(pass_left));
#ifdef DELAY_INTERPOSE
      if (move.isInterpose() && !read_interpose) continue;
#endif
#ifdef DELAY_CHECK_DEFENSE
      if (move.isCheck() &&
	  pass_left > 0 &&
	  !under_attack &&
	  !read_check_defense)
      {
	delayed_check_count++;
	continue;
      }
#endif

      unsigned int proof = move.h_proof;
      unsigned int disproof = move.h_disproof;

      bool is_old = false;
      PdNtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	const PathEncoding path_child(path, move.getMove());
	const PdNtesukiResult result_child =
	  record_child->getValueAnd<attacker>(pass_left, path_child);
	
	if (record_child->isVisited())
	{
	  /* ループ発見 */
#ifdef GHI_WORKAROUND
	  record->loop_path_list[pass_left].push_front(path);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
	  CATCH_DFPN;
#else
	  move.setCheckmateFail<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, ProofDisproof::LoopDetection(),
				      &move, NULL, false);
	  CATCH_DFPN;
#endif
	  RETURN (ProofDisproof::LoopDetection());
	}

	proof    = result_child.proof();
	disproof = result_child.disproof();

	if (result_child.isCheckmateSuccess())//証明
	{
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  move.setCheckmateSuccess<attacker>(pass_left);
#ifdef SIMULATE_SIBLINGS_SUCCESS
	  if (!move.isCheck())
	  {
	    TRY_DFPN;
	    simulateSiblingsSuccess<P>(record, record_child, pass_left, distance,
				       sibling_defense_success_count,
				       sibling_defense_count);
	    CATCH_DFPN;
	  }
	  //re search as simulation is done.
	  return ProofDisproof(1, 1);
#else
	  continue;
#endif
	}
	else if (result_child.isCheckmateFail())//反証
	{
#ifdef GHI_WORKAROUND
	  if (result_child == ProofDisproof::LoopDetection())
	  {
	    record->loop_path_list[pass_left].push_front(path);
	    TRY_DFPN;
	    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
	    CATCH_DFPN;
	    RETURN (ProofDisproof::LoopDetection());
	  }
#endif
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result_child, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN (result_child);
	}

	ntesuki_assert(proof < INITIAL_PROOF_LIMIT);
	ntesuki_assert(disproof < INITIAL_DISPROOF_LIMIT);
	is_old = (record_child->distance <= record->distance);
      }//has record


      /* Proof Disproof の調整はここで */
#if 0
      /* defense としての cost!!! */
      proof += move.c_proof;
      disproof += move.c_disproof;
#endif

      if (!is_old)
      {
	sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
				      proof, sum_proof);
      }
      else
      {
	max_proof = std::max(proof, max_proof);

	assert(proof != 0);
	assert(record_child);
	min_old_child_age = std::min(record_child->distance, min_old_child_age);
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
#ifdef DELAY_INTERPOSE
      if (read_interpose == false)
      {
	read_interpose = true;
	record->setReadInterpose(pass_left);
	TRY_DFPN;
	handleInterpose<P>(record, distance, pass_left);
	CATCH_DFPN;
	continue;
      }
#endif

#ifdef DELAY_CHECK_DEFENSE
# ifdef NO_CHECK_DEFENSE

#  ifdef GYAKUOUTE_LIMIT
      if (read_check_defense == false &&
	  gyakuoute_count < GYAKUOUTE_LIMIT)
      {
	read_check_defense = true;
	record->setReadCheckDefense(pass_left);
	continue;
      }
#  endif

#  ifdef READ_ATTACK_BACK_LIMIT
      if (!under_attack &&
	  pass_left > 0)
      {
	PdNtesukiResult result_defender =
	  record->getValueWithPath<defender>(pass_left - 1, path);
	if (!result_defender.isFinal())
	{
	  /* to make sure not to come back here
	   */
	  record->setResult<attacker>(pass_left, ProofDisproof::Bottom(),
				      NULL, NULL, false,
				      NULL, &state);
	  const unsigned int read_node_limit_orig = read_node_limit;
	  int ratio = 1;

	  if ((distance / 2) == 0)
	    ratio = 8;
	  else if ((distance / 2) == 1)
	    ratio = 2;

	  read_node_limit = node_count + READ_ATTACK_BACK_LIMIT * ratio;

	  PdNtesukiRecord::UnVisitLock unVisitLock(record);
	  TRY_DFPN;
	  result_defender = attack<P>(record, NULL, NULL,
				      INITIAL_PROOF_LIMIT, INITIAL_PROOF_LIMIT,
				      pass_left - 1, distance, 0);
	  CATCH_DFPN;

	  if (result_defender.isCheckmateSuccess())
	  {
	    ++attack_back_count;
	  }

	  read_node_limit = read_node_limit_orig;
	  RETURN_ON_STOP ProofDisproof::NoCheckmate();
	}

	result_defender = record->getValueWithPath<attacker>(pass_left, path);

	if (result_defender.isFinal())
	{
	  RETURN (result_defender);
	}
      }
#  endif

# else
      if (read_check_defense == false)
      {
	read_check_defense = true;
	record->setReadCheckDefense(pass_left);
	continue;
      }
# endif
#endif
      TRY_DFPN;
      record->setResult<attacker>(pass_left, ProofDisproof::Checkmate(),
				  NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN (ProofDisproof::Checkmate());
    }
    ntesuki_assert(disproof_child != 0);

    if (0 == sum_proof)/* we only have older children */
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }

    /* このノードの証明数・反証数を設定する
     */
    const PdNtesukiResult result_cur = ProofDisproof(sum_proof, disproof_child);
    record->setResult<attacker>(pass_left, result_cur, NULL, NULL, false);
   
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
    disproof_child = std::min(disproof_limit, disproof_child2 + NTESUKI_READ_ONE_MOVE);

    /* 手を試す
     */
    ntesuki_assert (best_move->isNormal());
    
    PdNtesukiRecord *record_child =
      table.allocateWithMove(record, distance + 1, *best_move);
    const PathEncoding path_child(path, best_move->getMove());
    PdNtesukiResult result_child = record_child->getValueWithPath<attacker>(pass_left,
									    path_child);
    if (!result_child.isFinal())
    {
      const PdNtesukiRecord *oracle_attack_child = best_move->isCheck() ?
	(record->getPass() ? record->getPass() : oracle_attack)	:
	NULL;

      int gyakuoute_count_child = gyakuoute_count;
      if (best_move->isCheck()) ++gyakuoute_count_child;

      DefenseHelper<NtesukiSearcher, P> helper(this,
					       result_child,
					       record_child,
					       oracle_attack_child,
					       oracle_defense,
					       proof_child,
					       disproof_child,
					       pass_left,
					       distance + 1,
					       gyakuoute_count_child);

      PlayMoveLock pml(moves_played, best_move->getMove());
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP ProofDisproof::NoCheckmate();

      if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
      {
	RETURN (record->getValueWithPath<attacker>(pass_left, path));
      }
    }

    /* 結果を吟味する
     */
    if (result_child.isCheckmateFail())
    {
#ifdef GHI_WORKAROUND
      if (result_child == ProofDisproof::LoopDetection())
      {
	record->loop_path_list[pass_left].push_front(path);
	TRY_DFPN;
	record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
	CATCH_DFPN;
	RETURN (result_child);
      }
#endif
      best_move->setCheckmateFail<attacker>(pass_left);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result_child, best_move, NULL, false);
      CATCH_DFPN;
      RETURN (result_child);
    }
    else if (result_child.isCheckmateSuccess())
    {
      best_move->setCheckmateSuccess<attacker>(pass_left);
#ifdef SIMULATE_SIBLINGS_SUCCESS
      if (!best_move->isCheck())
      {
	TRY_DFPN;
	simulateSiblingsSuccess<P>(record, best_move->getRecord(), pass_left, distance,
				   sibling_defense_success_count,
				   sibling_defense_count);
	CATCH_DFPN;
      }
#endif
    }
    ntesuki_assert(table.isConsistent<attacker>(record, state));
  }//for(;;)
}

template <Player P>
const Ptype
osl::ntesuki::NtesukiSearcher::StateModifier<P>::
ptype[] = { PAWN, KNIGHT, SILVER, GOLD, BISHOP, ROOK };

template <Player P>
osl::ntesuki::NtesukiSearcher::StateModifier<P>::
StateModifier(NumEffectState& state, bool verbose)
  : state(state), state_orig(state), verbose(verbose)
{
  const Player attacker = P;
  //const Player defender = PlayerTraits<P>::opponent;

  for (int i = 0; i < Ptype_Variance; i++)
  {
    max_handed[i] =  std::min(2, state.countPiecesOnStand(attacker, ptype[i]));
    handed[i] = 0;
  }
  if (verbose) std::cerr << "HANDING: ";
}

template <Player P>
bool
osl::ntesuki::NtesukiSearcher::StateModifier<P>::
next(bool success)
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;

  int i = 0;
  if (success)
  {
    success_hand_list.push_back(handed);
    while (i < Ptype_Variance && handed[i] == 0)
    {
      i++;
    }
    if (i != Ptype_Variance)
    {
      handed[i] = 0;
      ++i;
    }
  }
 retry:
  for (; i < Ptype_Variance; i++)
  {
    if (handed[i] == max_handed[i])
    {
      handed[i] = 0;
    }
    else
    {
      handed[i]++;
      break;
    }
  }

  if (i == Ptype_Variance)
  {
    state = state_orig;
    return false;
  }

  for (size_t j = 0; j < success_hand_list.size(); j++)
  {
    bool has_better = true;
    for (int k = 0; k < Ptype_Variance; k++)
    {
      if (success_hand_list[j][k] > handed[k])
	has_better = false;
    }
    if (has_better)
    {
      i = 0;
      goto retry;
    }
  }

  state = state_orig;
  if (verbose) std::cerr << "HANDING: ";
  for (int j = 0; j < Ptype_Variance; j++)
  {
    for (int k = 0; k < handed[j]; k++)
    {
      if (verbose) std::cerr << ptype[j] << " ";
      state = NumEffectState(state.emulateHandPiece(attacker, defender, ptype[j]));
    }
  }
  return true;
}

template <Player P>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  PdNtesukiRecord *record = table.allocate(key, PieceStand(WHITE, state), 0);
  passLimit = maxPass - 1;

  PdNtesukiResult result;
  if (attacker == state.getTurn())
  {
    result = attack<attacker>(record, NULL, NULL,
			      INITIAL_PROOF_LIMIT,
			      INITIAL_DISPROOF_LIMIT,
			      passLimit, 0, 0);
  }
  else//attacker != turn
  {
    if (0 == passLimit &&
	!EffectUtil::isKingInCheck(defender, state))
    {
      if (verbose) std::cerr << "No Check" << std::endl;
    }
    else
    {
      result = defense<defender>(record, NULL, NULL,
				 INITIAL_PROOF_LIMIT,
				 INITIAL_DISPROOF_LIMIT,
				 passLimit,
				 0, 0);
    }
  }

  if (node_count > read_node_limit || *stop_flag)
  {
    if (verbose) std::cerr << "Limit Reached\t" << result << std::endl;
    return ReadLimitReached;
  }
  else
  {
    if (verbose) std::cerr << result << std::endl;
    ntesuki_assert(table.isConsistent<attacker>(record, state));
    if (result.isCheckmateSuccess())
    {
      for (unsigned int i = 0; i <= passLimit; ++i)
      {
	if (record->getValue<attacker>(i).isCheckmateSuccess())
	{
	  return i;
	}
      }
    }
  }
  
  if (verbose) std::cerr << result << "\n";
  ntesuki_assert(result.isCheckmateFail());
  return NtesukiNotFound;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

#if 0
BUGS
assertion failed
in ../include/osl/ntesuki/pdNtesukiRecord.tcc line 546
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 871
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 1129
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 789
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 1483
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 789
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 1483
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 789
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 1483
assertion failed
in ../include/osl/ntesuki/ntesukiSearcher.tcc line 789
assertion failed
#endif
