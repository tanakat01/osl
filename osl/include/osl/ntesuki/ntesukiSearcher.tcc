/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"


using namespace osl;
using namespace osl::ntesuki;

//#define NO_AB_SIMULATION
//#define NO_ATTACK_BACK_BUT_SIMULATION

/* Enhancement common with checkmate
 */
#define DELAY_INTERPOSE
#define DELAY_NOPROMOTE

/* Enhancement specific to ntesuki
 */
//#define DUAL_LAMBDA
#define PASS_SIMULATION
#define PASS_ON_ATTACK

#define DELAY_CHECK_DEFENSE
#include "noCheckDefense.h" 
//#define GYAKUOUTE_LIMIT	2
#define READ_ATTACK_BACK_LIMIT 10000

//#define ISSHOGI_PROPAGATE_ORACLE_ATTACK
//#define ISSHOGI_PROPAGATE_ORACLE_DEFENSE
//#define READ_LESS_NTESUKI_FIRST_NODE_COUNT 1000

//#define READ_ATTACK_MOVES_ONLY

//must use with delay DELAY_CHECK_DEFENSE
#ifdef NO_CHECK_DEFENSE
#ifndef DELAY_CHECK_DEFENSE
#error   NO_CHECK_DEFENSE must be used with DELAY_CHECK_DEFENSE
#endif
#endif

//must use with delay NO_CHECK_DEFENSE
#ifdef GYAKUOUTE_LIMIT
#ifndef NO_CHECK_DEFENSE
#error   GYAKUOUTE_LIMIT must be used with NO_CHECK_DEFENSE
#endif
#endif

//must use with delay NO_CHECK_DEFENSE
#ifdef READ_ATTACK_BACK_LIMIT
#ifndef NO_CHECK_DEFENSE
#error   READ_ATTACK_BACK_LIMIT must be used with NO_CHECK_DEFENSE
#endif
#endif

//both gyakuoute limit and attack back limit should not be used
#ifdef GYAKUOUTE_LIMIT
#ifdef READ_ATTACK_BACK_LIMIT
#error   GYAKUOUTE_LIMIT cannot be used with READ_ATTACK_BACK_LIMIT
#endif
#endif

#ifndef NDEBUG
#define RETURN \
  ntesuki_assert(table.isConsistent<attacker>(record, state));\
  if (record->getValue<attacker>(pass_left).proof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValue<attacker>(pass_left).disproof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
  ntesuki_assert(result.isFinal() == record->getValue<attacker>(pass_left).isFinal());\
  return
#else
#define RETURN return
#endif

#define RETURN_ON_STOP \
  if (node_count > read_node_limit || *stop_flag)\
  {\
    return;\
  }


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
  PdNtesukiRecord* record;
  const PdNtesukiRecord* oracle_attack;
  const PdNtesukiRecord* oracle_defense;
  int distance;
  int gyakuoute_count;
public:
  AttackHelper(Search* searcher,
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
      searcher(searcher), record(record),
      oracle_attack(oracle_attack), oracle_defense(oracle_defense),
      distance(distance), gyakuoute_count(gyakuoute_count)
  {
  }
	
  void operator()(Position last_to)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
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
  PdNtesukiRecord* record;
  const PdNtesukiRecord* oracle_attack;
  const PdNtesukiRecord* oracle_defense;

  int distance;
  int gyakuoute_count;
public:
  DefenseHelper(Search* searcher,
		PdNtesukiRecord* record,
		const PdNtesukiRecord* oracle_attack,
		const PdNtesukiRecord* oracle_defense,
		unsigned int proof_limit,
		unsigned int disproof_limit,
		unsigned int pass_left,
		int distance,
		int gyakuoute_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left), searcher(searcher), record(record),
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
  result = record_pass->getValue<defender>(pass_left - 1);

  if (result.proof() >= disproof_limit ||
      result.disproof() >= proof_limit)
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
    if(!record_pass->getValue<attacker>(pass_left - 1).isFinal())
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
  DefenseHelper<NtesukiSearcher, P>helper(this,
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
  
  result = record_pass->getValue<defender>(pass_left - 1);
    
  if (result.isCheckmateSuccess())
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
	    
      if(record_child->getValue<attacker>(pass_left).isFinal())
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
void osl::ntesuki::NtesukiSearcher::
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

  const bool under_attack = EffectUtil::isKingInCheck(P, state);

  ++node_count;
  RETURN_ON_STOP;

  ntesuki_assert (!record->getValue<attacker>(pass_left).isFinal());
  if (record->getValue<attacker>(pass_left).isFinal())
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(record, state));
  
  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ? distance : record->distance;

  ntesuki_assert(record->getValue<attacker>(pass_left).proof() != 0);
  ntesuki_assert(record->getValue<attacker>(pass_left).disproof() != 0);
  ntesuki_assert(record->getValue<attacker>(pass_left).proof() < proof_limit);
  ntesuki_assert(record->getValue<attacker>(pass_left).disproof() < disproof_limit);

  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);

  result = record->getValue<attacker>(pass_left);
#ifdef DUAL_LAMBDA
  PdNtesukiResult result_defender = record->getValue<defender>(pass_left);
  unsigned int proof_limit_child =
    std::min(proof_limit, result.proof());
  unsigned int disproof_limit_child =
    std::min(disproof_limit, result.disproof());
  if (result_defender.proof() < disproof_limit_child &&
      result_defender.disproof() < proof_limit_child)
  {
    if (under_attack || pass_left > 0)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      defense<P>(record, NULL, NULL,
		 disproof_limit_child, proof_limit_child,
		 pass_left, distance, gyakuoute_count);
      CATCH_DFPN;
      result = record->getValue<attacker>(pass_left);
      if (result.isFinal())
      {
	RETURN;
      }
    }
  }
#endif

  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, mg);
    CATCH_DFPN;

    if (record->getValue<attacker>(pass_left).isFinal())
    {
      /* Immediate Checkmate */
      result = record->getValue<attacker>(pass_left);
      RETURN;
    }

    /* 攻め手がなくなる→失敗 */
    if (record->moves.empty())
    {
      result = ProofDisproof::NoCheckmate();
      TRY_DFPN;
      record->setResult<defender>(pass_left, ProofDisproof::NoEscape(),
				  NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN;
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
    if (!record_pass->getValue<defender>(pass_left - 1).isFinal())
    {
      unsigned int proof_limit_child = std::min(proof_limit, result.proof());
      unsigned int disproof_limit_child = std::min(disproof_limit, result.disproof());
      removeSlowAttack<P>(record, oracle_defense, distance,
			  proof_limit_child, disproof_limit_child,
			  pass_left);
    }
  }//PASS
#endif

  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    result = record->getValue<attacker>(pass_left - 1);
    if (result.proof() < proof_limit &&
	result.disproof() < disproof_limit)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      
      attack<P>(record, NULL, NULL,
		proof_limit, disproof_limit,
		pass_left - 1, distance, gyakuoute_count);
      
      CATCH_DFPN;
      RETURN_ON_STOP;
    }

    result = record->getValue<attacker>(pass_left);
    if (result.isFinal())
    {
      RETURN;
    }
  }
  ntesuki_assert(!moves.empty());
  ntesuki_assert(record->getValue<attacker>(pass_left).proof() != 0);
  ntesuki_assert(record->getValue<attacker>(pass_left).disproof() != 0);

  /* 攻める手の実行
   */
#ifdef DELAY_NOPROMOTE
  bool read_nopromote = false;
#endif
  for (;;)
  {
    ntesuki_assert(record->getValue<attacker>(pass_left).proof() != 0);
    ntesuki_assert(record->getValue<attacker>(pass_left).disproof() != 0);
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
      bool is_ntesuki = false;
      PdNtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	is_ntesuki = record_child->isNtesuki<attacker>(pass_left);
	assert(move.getRecord());
	if (record_child->isVisited())
	{
 	  /* ループ発見 */
	  //move.setCheckmateFail<attacker>(pass_left);
	  loop = true;
	  continue;
	}
	
	proof = record_child->getValue<attacker>(pass_left).proof();
	disproof = record_child->getValue<attacker>(pass_left).disproof();

	if (0 == disproof)//不詰み
	{
	  if (record_child->getValue<attacker>(pass_left) == ProofDisproof::PawnCheckmate())
	    pawn_checkmate = true;

	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<attacker>(pass_left);

	  continue;
	}
	else if (0 == proof)//詰み
	{
	  if (record_child->getValue<attacker>(pass_left).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail<attacker>(pass_left);
	    pawn_checkmate = true;
	    continue;
	  }
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  result = ProofDisproof::Checkmate();
	  move.setCheckmateSuccess<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN;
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
      if (!read_nopromote && (pass_left > 0 || pawn_checkmate))
      {
	read_nopromote = true;
	continue;
      }
#endif
      ntesuki_assert(proof_child == ProofDisproof::BigProofNumber);

      if (pawn_checkmate)/* 打歩詰めがあった */
      {
	assert(read_nopromote);
	result = ProofDisproof::PawnCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
	RETURN;
      }
      else if (loop) /* ループがあった */
      {
	result = ProofDisproof::LoopDetection();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
	RETURN;
      }
      else /* 全ての手が普通に反証された */
      {
	result = ProofDisproof::NoCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				    NULL, &state);
	CATCH_DFPN;
	RETURN;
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
#ifdef DUAL_LAMBDA
    {
      unsigned int proof_here = proof_child;
      proof_here += record->getValue<defender>(pass_left).disproof();
      unsigned int disproof_here = sum_disproof;
      if (under_attack || pass_left > 0)
      {
	disproof_here = std::min(disproof_here,
				 record->getValue<defender>(pass_left).proof());
      }
      result = ProofDisproof(proof_here, disproof_here);
    }
#else
    result = ProofDisproof(proof_child, sum_disproof);
#endif
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);

    /* 他を読む
     */
    if ((proof_limit <= proof_child) ||
	(disproof_limit <= sum_disproof))
    {
      ntesuki_assert(!result.isFinal());
      RETURN;
    }

    /* 手を試す
     */
    proof_child = std::min(proof_limit, proof_child2 + 1);
    ntesuki_assert(disproof_limit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproof_limit, disproof_child) - sum_disproof;

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, *best_move);
    ntesuki_assert(record_child);
    ntesuki_assert(best_move->getRecord());
    result = record_child->getValue<attacker>(pass_left);

    if (!result.isFinal())
    {
      const PdNtesukiRecord *oracle_defense_child = attack_get_oracle<attacker>(best_move, pass_left,
										record->getPass(), oracle_defense);

      AttackHelper<NtesukiSearcher, P> helper(this,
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
      RETURN_ON_STOP;

      if (record->getValue<attacker>(pass_left).isFinal())
      {
	result = record->getValue<attacker>(pass_left);
	RETURN;
      }
    }

    if (result.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      best_move->setCheckmateFail<attacker>(pass_left);
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      ntesuki_assert(best_move->getRecord());
      best_move->setCheckmateSuccess<attacker>(pass_left);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, best_move, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    else if (result.isCheckmateFail())
    {
      best_move->setCheckmateFail<attacker>(pass_left);
      if (result == ProofDisproof::PawnCheckmate())
      {
	best_move->setPawnDropCheckmate();
      }
    }
    ntesuki_assert(table.isConsistent<attacker>(record, state));
  }//for(;;)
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
  result = record_pass->getValue<attacker>(pass_left - 1);

  if (record_pass->isVisited())
  {
    ++blockByPass;
    result = ProofDisproof::LoopDetection();
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    CATCH_DFPN;
    return false;
  }

  if (0 == result.proof())//詰み
  {
    record->setNtesuki<attacker>(pass_left);
    return true;
  }
  else if (0 == result.disproof())//不詰み
  {
    ntesuki_assert(result.proof() >= ProofDisproof::PROOF_LIMIT);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    CATCH_DFPN;
    return false;
  }

  if (result.proof() >= proof_limit ||
      result.disproof() >= disproof_limit)//既に十分読んでいる
  {
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    return false;
  }

  ntesuki_assert(!result.isFinal());
  DefenseHelper<NtesukiSearcher, P> helper(this, record_pass, NULL, NULL,
					   proof_limit, disproof_limit,
					   pass_left - 1, distance + 1, 0);

  TRY_DFPN;
  ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, Move::PASS(P), helper);
  CATCH_DFPN;

  if (*stop_flag ||
      node_count > read_node_limit)
  {
    return false;
  }

  result = record_pass->getValue<attacker>(pass_left - 1);
  if (result.isCheckmateSuccess())
  {
    record->setNtesuki<attacker>(pass_left);
    return true;
  }
  else if (result.isCheckmateFail())
  {
    ++blockByPass;
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    CATCH_DFPN;
    return false;
  }

  record->setResult<attacker>(pass_left, result, NULL, NULL, false);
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
      
      if(record_child->getValue<attacker>(pass_left).isFinal())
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
void osl::ntesuki::NtesukiSearcher::
defense(PdNtesukiRecord* record,
	const PdNtesukiRecord* oracle_attack,
	const PdNtesukiRecord* oracle_defense,
	unsigned int proof_limit, unsigned int disproof_limit,
	int pass_left, unsigned short distance,
	int gyakuoute_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  ntesuki_assert(under_attack || (pass_left > 0));
  ntesuki_assert(!EffectUtil::isKingInCheck(attacker, state));

  ++node_count;
  RETURN_ON_STOP;

  ntesuki_assert(record);
  ntesuki_assert(!record->getValue<attacker>(pass_left).isFinal());
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(record, state));

  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ?
    distance : record->distance;

  if ((record->getValue<attacker>(pass_left).proof() >= proof_limit)
      || (record->getValue<attacker>(pass_left).disproof() >= disproof_limit))
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }

  result = record->getValue<attacker>(pass_left);
#ifdef DUAL_LAMBDA
  PdNtesukiResult result_defender = record->getValue<defender>(pass_left);
  unsigned int proof_limit_child =
    std::min(proof_limit, result.proof());
  unsigned int disproof_limit_child =
    std::min(disproof_limit, result.disproof());
  if (result_defender.proof() < disproof_limit_child &&
      result_defender.disproof() < proof_limit_child)
  {
    if (!under_attack || pass_left > 0)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      attack<P>(record, NULL, NULL,
		disproof_limit_child, proof_limit_child,
		pass_left, distance, gyakuoute_count);
      CATCH_DFPN;
      result = record->getValue<attacker>(pass_left);
      if (result.isFinal())
      {
	RETURN;
      }
    }
  }
#endif
  /* n が少ないときの結果を参照
   * - when n equals 0, this node is disproven unless is under attack
   */
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    result = record->getValue<attacker>(pass_left - 1);

    if (result.proof() < proof_limit &&
	result.disproof() < disproof_limit)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;

      defense<P>(record, oracle_attack, oracle_defense,
		 proof_limit, disproof_limit,
		 pass_left - 1, distance, gyakuoute_count);

      CATCH_DFPN;
      RETURN_ON_STOP;
    }

    result = record->getValue<attacker>(pass_left);
    if (result.isFinal())
    {
      RETURN;
    }
  }

  /* 通常の手生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpDefenseNode<P>(state, mg);
    CATCH_DFPN;

    if (record->getValue<attacker>(pass_left).isCheckmateFail())
    {
      /* By fixed searcher */
      result = record->getValue<attacker>(pass_left);
      RETURN;
    }
    else if (record->moves.empty())
    {
      result = ProofDisproof::NoEscape();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN;
    }
    else if (record->getValue<attacker>(pass_left).isFinal())
    {
      result = record->getValue<attacker>(pass_left);
      RETURN;
    }
  }
  NtesukiMoveList& moves = record->moves;
  ntesuki_assert(!moves.empty());
  ntesuki_assert(!record->getValue<attacker>(pass_left).isFinal());

  //PASS
  if (!record->isNtesuki<attacker>(pass_left) &&
      !under_attack)
  {
#ifdef ISSHOGI_PROPAGATE_ORACLE_ATTACK
    if (oracle_attack &&
	!record->hasTriedPropagatedOracle<attacker>(pass_left))
    {
      record->triedPropagatedOracle<attacker>(pass_left);

      PdNtesukiRecord* record_pass = table.allocatePass<P>(record, distance);
      ntesuki_assert(record_pass);
      if(!record_pass->getValue<attacker>(pass_left - 1).isFinal())
      {
	isshogi_defense_count++;
	bool simulation_result;
	CallSimulationDefense<NtesukiSimulationSearcher, P>
	  helper(simulator, record_pass, oracle_attack,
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
    TRY_DFPN;
    if (!verifyNtesuki<P>(record, distance,
			  proof_limit,
			  disproof_limit,
			  pass_left))
    {
      RETURN;
    }
    CATCH_DFPN;
#if 0
    if (verbose)
    {
      for (unsigned int i = 0; i < moves_played.size(); i++)
      {
	std::cerr << moves_played[i] << "\n";
      }
      std::cerr << "\n";
    }
#endif

    if (record->getValue<attacker>(pass_left).isFinal())
    {
      result = record->getValue<attacker>(pass_left);
      RETURN;
    }
    
    //the first time we succeeded a pass
#ifdef PASS_SIMULATION
    const PdNtesukiRecord* record_best = record->getPass();
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      PdNtesukiRecord *record_child = table.allocateWithMove(record,
							     distance + 1,
							     move);
      ntesuki_assert(record_child);
      if(record_child->getValue<attacker>(pass_left).isCheckmateFail())
      {
	break;
      }
      else if(record_child->getValue<attacker>(pass_left).isCheckmateSuccess())
      {
	continue;
      }
      bool simulation_result;
      pass_count++;
      CallSimulationDefense<NtesukiSimulationSearcher, P>
	helper(simulator, record_child, record_best,
	       pass_left, distance + 1, simulation_result);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
      RETURN_ON_STOP;

      if (simulation_result)
      {
	pass_success_count++;
	assert(record_child->getValue<attacker>(pass_left).isCheckmateSuccess());
	move.setBySimulation();
	move.setCheckmateSuccess<attacker>(pass_left);
      }
      else if (record_child->getValue<attacker>(pass_left).isCheckmateFail())
      {
	break;
      }
      else
      {
      }
    }
#endif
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
	  !read_check_defense)
      {
	delayed_check_count++;
	continue;
      }
#endif

      unsigned int proof = move.h_proof;
      unsigned int disproof = move.h_disproof;

      bool is_old = false;
      PdNtesukiRecord *record_child = NULL;

      record_child = table.findWithMove(record, move);
      if (record_child)
      {
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  result = ProofDisproof::LoopDetection();
	  move.setCheckmateFail<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN;
	}
	
	proof    = record_child->getValue<attacker>(pass_left).proof();
	disproof = record_child->getValue<attacker>(pass_left).disproof();
	if (0 == proof)//詰み
	{
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  move.setCheckmateSuccess<attacker>(pass_left);
	  continue;
	}
	else if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  result = record_child->getValue<attacker>(pass_left);
	  move.setCheckmateFail<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN;
	}

	ntesuki_assert(proof < INITIAL_PROOF_LIMIT);
	ntesuki_assert(disproof < INITIAL_DISPROOF_LIMIT);
	is_old = (record_child->distance <= record->distance);
      }//has record

      /* Proof Disproof の調整はここで */
      proof += move.c_proof;
      disproof += move.c_disproof;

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
#ifdef NO_CHECK_DEFENSE

#ifdef GYAKUOUTE_LIMIT

      if (read_check_defense == false &&
	  gyakuoute_count < GYAKUOUTE_LIMIT)
      {
	read_check_defense = true;
	record->setReadCheckDefense(pass_left);
	continue;
      }
#endif

#ifdef READ_ATTACK_BACK_LIMIT
      if (!under_attack &&
	  pass_left > 0)
      {
	PdNtesukiResult result_defender =
	  record->getValue<defender>(pass_left - 1);
	if (!result_defender.isFinal())
	{
	  const unsigned int read_node_limit_orig = read_node_limit;
	  read_node_limit = node_count + READ_ATTACK_BACK_LIMIT;

	  PdNtesukiRecord::UnVisitLock unVisitLock(record);
	  TRY_DFPN;
	  attack<P>(record, NULL, NULL,
		    INITIAL_PROOF_LIMIT, INITIAL_PROOF_LIMIT,
		    pass_left - 1, distance, 0);
	  CATCH_DFPN;

	  read_node_limit = read_node_limit_orig;
	  RETURN_ON_STOP;
	}

	result = record->getValue<attacker>(pass_left);

	if (result.isFinal())
	{
	  RETURN;
	}

      }

#endif

#else
      if (read_check_defense == false)
      {
	read_check_defense = true;
	record->setReadCheckDefense(pass_left);
	continue;
      }
#endif
#endif
      result = ProofDisproof::Checkmate();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN;
    }
    ntesuki_assert(disproof_child != 0);

    if (0 == sum_proof)/* we only have older children */
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }

    /* このノードの証明数・反証数を設定する
     */
#ifdef DUAL_LAMBDA
    {
      unsigned int proof_here = sum_proof;
      proof_here += record->getValue<defender>(pass_left).disproof();
      unsigned int disproof_here = disproof_child;
      if (!under_attack || pass_left > 0)
      {
	disproof_here = std::min(disproof_here,
				 record->getValue<defender>(pass_left).proof());
      }
      result = ProofDisproof(proof_here, disproof_here);
    }
#else
    result = ProofDisproof(sum_proof, disproof_child);
#endif
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
   
    /* 他を読む
     */
    if ((disproof_limit <= disproof_child) ||
	(proof_limit <= sum_proof))
    {
      ntesuki_assert(!result.isFinal());
      RETURN;
    }

    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proof_limit, proof_child) - sum_proof;
    ntesuki_assert(proof_limit > sum_proof);// disproof_child
    disproof_child = std::min(disproof_limit, disproof_child2 + 1);

    /* 手を試す
     */
    ntesuki_assert (best_move->isNormal());
    
    PdNtesukiRecord *record_child =
      table.allocateWithMove(record, distance + 1, *best_move);
    result = record_child->getValue<attacker>(pass_left);
    if (!result.isFinal())
    {
      const PdNtesukiRecord *oracle_attack_child = best_move->isCheck() ?
	(record->getPass() ? record->getPass() : oracle_attack)	:
	NULL;

      int gyakuoute_count_child = gyakuoute_count;
      if (best_move->isCheck()) ++gyakuoute_count_child;

      DefenseHelper<NtesukiSearcher, P> helper(this,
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
      RETURN_ON_STOP;

      if (record->getValue<attacker>(pass_left).isFinal())
      {
	result = record->getValue<attacker>(pass_left);
	RETURN;
      }
    }

    /* 結果を吟味する
     */
    if (result.isCheckmateFail())
    {
      best_move->setCheckmateFail<attacker>(pass_left);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, best_move, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    else if (result.isCheckmateSuccess())
    {
      best_move->setCheckmateSuccess<attacker>(pass_left);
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
#if 0
template <Player P>
void osl::ntesuki::NtesukiSearcher::
populateAttackBackOraclePool(int pass_left)
{
#ifndef NO_AB_SIMULATION
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  if (pass_left < 0) return;

  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  if (!under_attack)
  {
    StateModifier<attacker> modifier(state, verbose);
    bool success;
    do
    {
      //TODO should doUndoMoveOrPass(PASS(P))
      path.pushMove(Move::PASS(P));
      state.changeTurn();
      const HashKey key = HashKey::calcHash(state);
      PdNtesukiRecord *record = table.allocate(key, 1);

      if (record->getValue<defender>(pass_left).isFinal())
      {
	result = record->getValue<defender>(pass_left);
      }
      else
      {
	assert(state.getTurn() == defender);
	attack<defender>(record, NULL, 1000, 1000,
			 pass_left, 0, 0);
      }
      path.popMove(Move::PASS(P));

      if (verbose) std::cerr << result << "\t" << record->valueBeforeFinal() << "\n";

      success = result.isCheckmateSuccess();
      if (success)
      {
	attackBackOraclePool.addSuccess(pass_left, record);
	attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						  record->valueBeforeFinal().proof());
	attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					       record->valueBeforeFinal().disproof());
      }
      else if (result.isCheckmateFail())
      {
	attackBackOraclePool.addFail(pass_left, record);
	attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						  record->valueBeforeFinal().proof());
	attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					       record->valueBeforeFinal().disproof());
      }
    }
    while(modifier.next(success));
  }
  else
  {
    if (verbose) std::cerr << "CANNOT PASS\t";
    const HashKey key = HashKey::calcHash(state);  
    PdNtesukiRecord *record = table.allocate(key, 1);

    ntesuki_assert(state.getTurn() == attacker);
    defense<attacker>(record, NULL, 1000, 1000, pass_left, 0, 0);

    if (verbose) std::cerr << result << "\t" << record->valueBeforeFinal() << "\n";
    if (result.isCheckmateSuccess())
    {
      attackBackOraclePool.addSuccess(pass_left, record);
      attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						record->valueBeforeFinal().proof());
      attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					     record->valueBeforeFinal().disproof());
    }
    else if (result.isCheckmateFail())
    {
      attackBackOraclePool.addFail(pass_left, record);
      attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						record->valueBeforeFinal().proof());
      attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					     record->valueBeforeFinal().disproof());
    }
  }
#endif
  if (ProofDisproof::BigProofNumber == attack_back_estimated_proof)
  {
    attack_back_estimated_proof = 1;
  }
  if (ProofDisproof::BigProofNumber == attack_back_estimated_disproof)
  {
    attack_back_estimated_disproof = 1;
  }
  ntesuki_assert(state.getTurn() == P);
}
#endif

template <Player P>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  PdNtesukiRecord *record = table.allocate(key, PieceStand(WHITE, state), 0);
  passLimit = maxPass - 1;
  result = record->getValue<attacker>(passLimit);

  if (attacker == state.getTurn())
  {
    attack<attacker>(record, NULL, NULL,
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
      defense<defender>(record, NULL, NULL,
			INITIAL_PROOF_LIMIT,
			INITIAL_DISPROOF_LIMIT,
			passLimit,
			0, 0);
    }
  }

  if (node_count > read_node_limit || *stop_flag)
  {
    if (verbose) std::cerr << "Limit Reached" << std::endl;
    return ReadLimitReached;
  }
  if (verbose) std::cerr << result << std::endl;

  ntesuki_assert(table.isConsistent<attacker>(record, state));
  if (result.isCheckmateSuccess()) return passLimit;
  
  ntesuki_assert(result.isCheckmateFail());
  return NtesukiNotFound;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
