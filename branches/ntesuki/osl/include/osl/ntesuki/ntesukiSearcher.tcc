/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/attackBackOraclePool.h"
#include "osl/apply_move/applyMoveWithPath.h"

using namespace osl;
using namespace osl::ntesuki;

//#define NO_AB_SIMULATION
//#define NO_SIMULATION

#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(table.isConsistent<attacker>(key, state));\
  if (record->getValue<attacker>(pass_left).proof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValue<attacker>(pass_left).disproof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
  CATCH_DFPN; \
  return
#else
#define RETURN return
#endif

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
  assert(r <= sum);
  return sum;
}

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
  const HashKey& key;
  int distance;
  int non_checkmove_count;
public:
  AttackHelper(Search* searcher,
	       const HashKey& key,
	       unsigned int proof_limit,
	       unsigned int disproof_limit,
	       unsigned int pass_left,
	       int distance,
	       int non_checkmove_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left),
      searcher(searcher), key(key),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (key, proof_limit, disproof_limit, pass_left, p,
       distance, non_checkmove_count);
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
  const HashKey& key;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationAttack(Search& simulator,
		       const HashKey& key,
		       PdNtesukiRecord *record,
		       const PdNtesukiRecord *record_orig,
		       unsigned int pass_left,
		       int distance,
		       bool& simulation_result)
    : simulator(simulator), key(key),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position p)
  {
    simulation_result = simulator.template
      startFromDefenseDisproof<PlayerTraits<P>::opponent>
      (key, record, record_orig, pass_left, distance, p);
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
  const HashKey& key;
  int distance;
  int non_checkmove_count;
public:
  DefenseHelper(Search* searcher,
		const HashKey& key,
		unsigned int proof_limit,
		unsigned int disproof_limit,
		unsigned int pass_left,
		int distance,
		int non_checkmove_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left), searcher(searcher), key(key),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }

  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (key, proof_limit, disproof_limit, pass_left, distance, non_checkmove_count);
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
  const HashKey& key;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationDefense(Search& simulator,
			const HashKey& key,
			PdNtesukiRecord *record,
			const PdNtesukiRecord *record_orig,
			unsigned int pass_left,
			int distance,
			bool& simulation_result)
    : simulator(simulator), key(key),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position p)
  {
    simulation_result = simulator.template
      startFromAttackProof<PlayerTraits<P>::opponent>
      (key, record, record_orig, pass_left, distance);
  }
}; // Call Simulation Defense


/* ===================
 * Constructor / Destructor
 */
osl::ntesuki::NtesukiSearcher::
NtesukiSearcher(State& state,
		NtesukiAttackMoveGenerator *gam,
		NtesukiDefenseMoveGenerator *gdm,
		unsigned int table_limit,
		volatile bool *stop_flag,
		bool verbose,
		int maxPass)
  : state(state), gam(gam), gdm(gdm),
    node_count(0),
    maxPass(maxPass),  verbose(verbose), stop_flag(stop_flag),
    path(state.getTurn()),
    table(table_limit, verbose),
    simulator(state, gam, gdm, path, table, verbose),
    blockByAttackBack(0), blockByPass(0),
    attack_back_estimated_proof(ProofDisproof::BigProofNumber),
    attack_back_estimated_disproof(ProofDisproof::BigProofNumber)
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
	      << "/" << read_node_limit << "\n";
  }
}

PdNtesukiTable& 
osl::ntesuki::NtesukiSearcher::
getTable()
{
  return table;
}

/* ===================
 * Attack
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
attack(const HashKey& key,
       unsigned int proof_limit, unsigned int disproof_limit,
       const int pass_left, unsigned short distance,
       int non_checkmove_count)
{
  const Player attacker = P;
#ifndef NDEBUG
  const Player defender = PlayerTraits<P>::opponent;
#endif
  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proof_limit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  ++node_count;
  if (node_count > read_node_limit || (*stop_flag))
  {
    throw ReadNodeLimit();
  }

  /* 敵玉に王手がかかっているか調べる
   */
#ifndef NDEBUG
  const Position defense_king_position
    = state.template getKingPosition<defender>();
  const bool is_check
    = state.hasEffectBy<attacker>(defense_king_position);
  ntesuki_assert (!is_check);
#endif
  ntesuki_assert(pass_left >= 0);

  PdNtesukiRecord *record = table.allocate(key, distance);
  if (record->getValue<attacker>(pass_left).isFinal())
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(key, state));
  
  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getValue<attacker>(pass_left).proof() >= proof_limit)
      || (record->getValue<attacker>(pass_left).disproof() >= disproof_limit))
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }

  /* 結果を Hash に格納
   */
  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);
  result = ProofDisproof(proof_limit, disproof_limit);
  TRY_DFPN;
  record->setResult<attacker>(pass_left, result, NULL, NULL, false);
  CATCH_DFPN;

  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, gam, pass_left);
    CATCH_DFPN;
    if (record->getValue<attacker>(pass_left).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }
  NtesukiMoveList& moves = record->moves<attacker>();

  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    //force search of less ntesuki
    if (!record->getValue<attacker>(pass_left - 1).isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      attack<P>(key, proof_limit, disproof_limit,
		pass_left - 1, distance, non_checkmove_count);
      CATCH_DFPN;
    }
    else
    {
      result = record->getValue<attacker>(pass_left - 1);
    }

    if (result.isCheckmateSuccess())
    {
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result,
				  record->getBestMove<attacker>(pass_left - 1),
				  record->getDominator<attacker>(pass_left - 1),
				  false);
      CATCH_DFPN;
      RETURN;
    }
    else if (!result.isCheckmateFail())
    {
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
  }
  /* 攻め手がなくなる→失敗 */
  if (moves.empty())
  {
    result = ProofDisproof::NoCheckmate();
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    CATCH_DFPN;
    RETURN;
  }
  ntesuki_assert(!moves.empty());

  /*
   * 攻める手の実行
   */
  for (;;)
  {
    unsigned int min_proof = ProofDisproof::BigProofNumber,
      sum_disproof = 0,	//for non-old children
      max_disproof = 0;	//for old children
    unsigned int proof_child = ProofDisproof::BigProofNumber,
      proof_child2   = ProofDisproof::BigProofNumber,
      disproof_child = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    /* min_proof, sum_disproof, selectChild
     */
    bool loop = false;
    bool depthlimit_cut = false;
    unsigned short min_old_child_age = SHRT_MAX;

    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isCheckmateFail<attacker>(pass_left)) continue;
      if (!move.isCheck() && 0 == pass_left) continue;

      unsigned int proof = 1;
      unsigned int disproof = 1;

      bool is_old = false;
      const HashKey key_child = key.newHashWithMove(move.getMove());
      PdNtesukiRecord *record_child = table.findWithMove(key_child, move);
      if (record_child)
      {
	ntesuki_assert(move.getRecord());
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  loop = true;
	  continue;
	}
	
	proof = record_child->getValue<attacker>(pass_left).proof();
	disproof = record_child->getValue<attacker>(pass_left).disproof();

	if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<attacker>(pass_left);

	  continue;
	}
	else if (0 == proof)//詰み
	{
	  if (0 == pass_left &&
	      record_child->getValue<attacker>(pass_left).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail<attacker>(pass_left);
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

	ntesuki_assert(INITIAL_DISPROOF_LIMIT <= disproof ^ proof != 0);
	is_old = (record_child->distance <= record->distance);
      }
      else
      {
      }

      /* Proof Disproof の調整はここで
       */
      /* ここからこの手の Proof Disproof を利用して計算
       */
      min_proof = std::min(proof, min_proof);

      if (!is_old)
      {
	sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					 disproof, sum_disproof);
      }
      else
      {
	max_disproof = std::max(disproof, max_disproof);

	ntesuki_assert(disproof != 0);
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
    }//selectChild

    if (best_move == NULL)
    {
      if (depthlimit_cut) /* ちゃんと読んでいないノードがある */
      {
	result = ProofDisproof::AttackBack(); /* TODO 専用の状態を作成 */
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      if (loop) /* ループがあった */
      {
	result = ProofDisproof::LoopDetection();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      else /* 全ての手が普通に反証された */
      {
	result = ProofDisproof::NoCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
    }

    ntesuki_assert((min_proof != 0)  ^
		   (sum_disproof >= ProofDisproof::DISPROOF_LIMIT));

    /* we only have older children
     *  We might have to re-search
     */
    if (0 == sum_disproof)
    {
      sum_disproof = max_disproof;
      record->distance = min_old_child_age;
    }

    if ((proof_limit <= min_proof) ||
	(disproof_limit <= sum_disproof))
    {
      result = ProofDisproof(min_proof, sum_disproof);
      ntesuki_assert(!result.isFinal());
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }

    /* 手を試す
     */
    proof_child = std::min(proof_limit, proof_child2 + 1);
    ntesuki_assert(disproof_limit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproof_limit, disproof_child) - sum_disproof;

    int non_checkmove_count_child = non_checkmove_count;
    if (!best_move->isCheck()) ++non_checkmove_count_child;

    HashKey key_child = key.newHashWithMove(best_move->getMove());
    AttackHelper<NtesukiSearcher, P> helper(this,
					    key_child,
					    proof_child,
					    disproof_child,
					    pass_left,
					    distance + 1,
					    non_checkmove_count_child);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
    CATCH_DFPN;

    table.findWithMove(key_child, *best_move);//set record for best_move

    if (0 == pass_left &&
	result.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      best_move->setCheckmateFail<attacker>(pass_left);
      result = ProofDisproof::PawnCheckmate();
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      best_move->setCheckmateSuccess<attacker>(pass_left);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, best_move, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    else if (result.isCheckmateFail())
    {
      best_move->setCheckmateFail<attacker>(pass_left);
#ifndef NO_SIMULATION
      const PdNtesukiRecord* record_best = best_move->getRecord();
      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); ++move_it)
      {
	NtesukiMove& move = *move_it;
	if ((0 == pass_left) && !move.isCheck())
	  continue;
	if (move.isCheck() ^ best_move->isCheck())
	  continue;

	const HashKey key_child = key.newHashWithMove(move.getMove());
	PdNtesukiRecord *record_child = table.allocateWithMove(key_child,
							       distance + 1,
							       move);

	if (record_child->getValue<attacker>(pass_left).isFinal())
	  continue;

	if (record_child->isVisited())
	  continue;

	bool simulation_result;
	CallSimulationAttack<NtesukiSimulationSearcher, P> helper(simulator,
								  key_child,
								  record_child,
								  record_best,
								  pass_left,
								  distance + 1,
								  simulation_result);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;

	ntesuki_assert(move.getRecord());
      }
#endif
    }
    ntesuki_assert(table.isConsistent<attacker>(key, state));
  }//for(;;)
}

/* ===================
 * Defense
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
defense(const HashKey& key, unsigned int proof_limit, unsigned int disproof_limit,
	int pass_left, Position last_to, unsigned short distance,
	int non_checkmove_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;

  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  const Position defense_king_position
    = state.template getKingPosition<defender>();
  const bool under_attack
    = state.hasEffectBy<attacker>(defense_king_position);
  ntesuki_assert(under_attack || (pass_left > 0));

#ifndef NDEBUG
  const Position attack_king_position
    = state.template getKingPosition<attacker>();
  const bool invalid_state
    = state.hasEffectBy<defender>(attack_king_position);
  ntesuki_assert(!invalid_state);
#endif

  ++node_count;
  if (node_count > read_node_limit || (*stop_flag))
  {
    throw ReadNodeLimit();
  }

  PdNtesukiRecord* record = table.allocate(key, distance);
  if (record->getValue<attacker>(pass_left).isFinal())
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;;
  }
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(key, state));

  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getValue<attacker>(pass_left).proof() >= proof_limit)
      || (record->getValue<attacker>(pass_left).disproof() >= disproof_limit))
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }
  result = ProofDisproof(proof_limit, disproof_limit);
  TRY_DFPN;
  record->setResult<attacker>(pass_left, result, NULL, NULL, false);
  CATCH_DFPN;

  /* n が少ないときの結果を参照
   * - when n equals 0, this node is disproven unless is under attack
   */
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    if (!record->getValue<attacker>(pass_left - 1).isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      defense<P>(key, proof_limit, disproof_limit,
		 pass_left - 1, last_to, distance, non_checkmove_count);
      CATCH_DFPN;
    }
    else
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    if (result.isCheckmateSuccess())
    {
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result,
				  record->getBestMove<attacker>(pass_left - 1),
				  record->getDominator<attacker>(pass_left - 1),
				  false);
      CATCH_DFPN;
      RETURN;
    }
    else if (!result.isCheckmateFail())
    {
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result,
				  record->getBestMove<attacker>(pass_left - 1),
				  record->getDominator<attacker>(pass_left - 1),
				  false);
      CATCH_DFPN;
      RETURN;
    }
  }

  /* 通常の手生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    record->setUpDefenseNode<P>(state, gdm, under_attack, last_to);
    if (record->moves<attacker>().empty())
    {
      result = ProofDisproof::NoEscape();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    //ATTACK_BACK_COULD_BE_HERE
  }
  NtesukiMoveList& moves = record->moves<attacker>();
  ntesuki_assert(!moves.empty());
  ntesuki_assert(!record->getValue<attacker>(pass_left).isFinal());
  /* 受ける手の実行
   */
  for (;;)
  {
    /* min_disproof, sum_proof, selectChild を実行
     */
    unsigned int 
      sum_proof = 0,	//for non-old children
      max_proof = 0;	//for old children
    unsigned int disproof_child = ProofDisproof::BigProofNumber,
      disproof_child2 = ProofDisproof::BigProofNumber,
      proof_child     = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    unsigned short min_old_child_age = SHRT_MAX;

    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isCheckmateSuccess<attacker>(pass_left)) continue;
      ntesuki_assert(!move.isCheckmateFail<attacker>(pass_left));

      unsigned int proof = move.getProof();
      unsigned int disproof = move.getDisproof();

      bool is_old = false;
      PdNtesukiRecord *record_child = NULL;

      /* 通常の手を調べる */
      if (move.isNormal())
      {
	const HashKey key_child = key.newHashWithMove(move.getMove());
	record_child = table.findWithMove(key_child, move);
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
	  ntesuki_assert(INITIAL_PROOF_LIMIT <= proof ^ disproof != 0);
	  is_old = (record_child->distance <= record->distance);
	}//has record
      }//normal move

      /* パスを調べる */
      else if (move.isPass())
      {
	ntesuki_assert(pass_left > 0);
	const HashKey key_child = key.newHashWithMove(move.getMove());
      
	record_child = table.findWithMove(key_child, move);
	if (record_child)
	{
	  if (record_child->isVisited())
	  {
	    ++blockByPass;
	    result = ProofDisproof::LoopDetection();
	    move.setCheckmateFail<attacker>(pass_left);
	    TRY_DFPN;
	    record->setResult<attacker>(pass_left, result, &move, NULL, false);
	    CATCH_DFPN;
	    RETURN;
	  }

	  proof    = record_child->getValue<attacker>(pass_left - 1).proof();
	  disproof = record_child->getValue<attacker>(pass_left - 1).disproof();

	  if (0 == proof)//詰み
	  {
	    move.setCheckmateSuccess<attacker>(pass_left);
	    continue;
	  }
	  else if (0 == disproof)//不詰み
	  {
	    ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	    result = record_child->getValue<attacker>(pass_left - 1);
	    move.setCheckmateFail<attacker>(pass_left);
	    TRY_DFPN;
	    record->setResult<attacker>(pass_left, result, &move, NULL, false);
	    CATCH_DFPN;
	    RETURN;
	  }
	}//has record
      }//pass

      /* 反撃の手を調べる */
      else if (move.isAttackBack())
      {
	if (pass_left == 0) continue;
	//things here should change
	record_child = record;
	move.setRecord(record);

	proof    = record_child->getValue<defender>(pass_left - 1).disproof();
	disproof = record_child->getValue<defender>(pass_left - 1).proof();

	if (0 == proof)//詰み
	{
	  move.setCheckmateSuccess<attacker>(pass_left);
	  continue;
	}
	else if (0 == disproof)//不詰み
	{
	  ++blockByAttackBack;
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  result = ProofDisproof::AttackBack();
	  move.setCheckmateFail<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN;
	}
	else if (proof == 1 && disproof == 1)
	{
	  proof = attack_back_estimated_proof;
	  disproof = attack_back_estimated_disproof;
	}
      }// attack back
      ntesuki_assert(disproof != 0);

      if (!is_old)
      {
	sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
				      proof, sum_proof);
      }
      else
      {
	max_proof = std::max(proof, max_proof);

	ntesuki_assert(proof != 0);
	ntesuki_assert(record_child);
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
      result = ProofDisproof::Checkmate();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    ntesuki_assert(disproof_child != 0);
    if ((sum_proof >= ProofDisproof::PROOF_LIMIT))
    {
      std::cerr << "\n" << pass_left << "\n"
		<< "disproof\t" << disproof_child
		<< "\nsum_proof\t" << sum_proof << "\n";
      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); ++move_it)
      {
	if (move_it->getRecord())
	  std::cerr << *move_it << "\n"
		    << *(move_it->getRecord());
	else
	  std::cerr << *move_it << "\n proof\t\t"
		    << (move_it->getProof()) << "\n disproof\t"
		    << (move_it->getDisproof())
		    << "\n";
      }
      
      abort();
    }

    if (0 == sum_proof)/* we only have older children */
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }
    
    if ((disproof_limit <= disproof_child) ||
	(proof_limit <= sum_proof))
    {
      result = ProofDisproof(sum_proof, disproof_child);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }

    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proof_limit, proof_child) - sum_proof;
    ntesuki_assert(proof_limit > sum_proof);// disproof_child
    disproof_child = std::min(disproof_limit, disproof_child2 + 1);

    /* 手を試す
     */

    /* 通常の手を試す */
    if (best_move->isNormal())
    {
      HashKey key_child = key.newHashWithMove(best_move->getMove());
      DefenseHelper<NtesukiSearcher, P> helper(this,
					       key_child,
					       proof_child,
					       disproof_child,
					       pass_left,
					       distance + 1,
					       non_checkmove_count);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      table.findWithMove(key_child, *best_move);
    }

    /* パスを試す */
    else if (best_move->isPass())
    {
      ntesuki_assert(pass_left > 0);
      HashKey key_child = key.newHashWithMove(best_move->getMove());
      DefenseHelper<NtesukiSearcher, P> helper(this,
					       key_child,
					       proof_child,
					       disproof_child,
					       pass_left - 1,
					       distance + 1,
					       non_checkmove_count);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      table.findWithMove(key_child, *best_move);
    }
    /* 反撃を試す */
    else if (best_move->isAttackBack())
    {
      ntesuki_assert(pass_left > 0);
      result = ProofDisproof();
      best_move->setRecord(record);

#ifndef NO_AB_SIMULATION
      /* 反撃のシミュレーション
       */
      PdNtesukiRecord *record_child = record;
      HashKey key_orig;
      while (!result.isFinal() &&
	     attackBackOraclePool.getSuccess(pass_left - 1, record->age, key_orig))
      {
	PdNtesukiRecord *record_child_orig = table.find(key_orig);
	TRY_DFPN;
	bool simulation_result = simulator.template
	  startFromAttackProof<defender>(key, record_child, record_child_orig,
					 pass_left - 1, distance);
	result = record_child->getValue<defender>(pass_left - 1);
	if (simulation_result)
	{
	  TRY_DFPN;
	  ++blockByAttackBack;
	  result = ProofDisproof::AttackBack();
	  best_move->setCheckmateFail<attacker>(pass_left);
	  record->setResult<attacker>(pass_left, result, best_move, NULL, true);
	  CATCH_DFPN;
	  RETURN;
	}

	CATCH_DFPN;
      }
#endif
      if (!result.isFinal())
      {
	TRY_DFPN;
	// notice that the proof and disproof number is swapped here
	PdNtesukiRecord::UnVisitLock unVisitLock(record);
	attack<P>(key, disproof_child, proof_child,
		  pass_left - 1, distance, 0);
	CATCH_DFPN;
#if 0
	//#ifndef NO_AB_SIMULATION
	if (result.isCheckmateSuccess())
	{
	  std::cerr << "ADDING: " << key.getPieceStand()
		    << "\n";
	  attackBackOraclePool.addSuccess(pass_left -  1, key);
	}
#endif
      }

      if (result.isCheckmateSuccess())
      {
	//attack back success
	++blockByAttackBack;
	result = ProofDisproof::AttackBack();
      }
      else
      {
	// swap the proof and disproof back
	unsigned int proof_ab = result.proof();
	unsigned int disproof_ab = result.disproof();
	result = ProofDisproof(disproof_ab, proof_ab);
      }
    }
    else
    {
      ntesuki_assert(false);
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
#ifndef NO_SIMULATION
      //if (!best_move->isAttackBack())
      if (best_move->isPass())
      {
	const PdNtesukiRecord* record_best = best_move->getRecord();
	for (NtesukiMoveList::iterator move_it = moves.begin();
	     move_it != moves.end(); ++move_it)
	{
	  NtesukiMove& move = *move_it;
	  if (!move.isValid())
	  {
	    continue;
	  }

	  const HashKey key_child = key.newHashWithMove(move.getMove());
	  PdNtesukiRecord *record_child = table.allocateWithMove(key_child,
								 distance + 1,
								 move);

	  if(record_child->getValue<attacker>(pass_left).isFinal())
	  {
	    ntesuki_assert(record_child->getValue<attacker>(pass_left).
			   isCheckmateSuccess());
	    continue;
	  }
	  ntesuki_assert(record_child->getBestMove<attacker>(pass_left) == NULL);

	  bool simulation_result;
	  CallSimulationDefense<NtesukiSimulationSearcher, P> helper(simulator,
								     key_child,
								     record_child,
								     record_best,
								     pass_left,
								     distance + 1,
								     simulation_result);
	  TRY_DFPN;
	  ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	  CATCH_DFPN;
	  ntesuki_assert(move.getRecord());
	}
      }
#endif
    }
    ntesuki_assert(table.isConsistent<attacker>(key, state));
  }//for(;;)
}

template <Player P>
const Ptype
osl::ntesuki::NtesukiSearcher::StateModifier<P>::
ptype[] = { PAWN, KNIGHT, SILVER, GOLD, BISHOP, ROOK };

template <Player P>
osl::ntesuki::NtesukiSearcher::StateModifier<P>::
StateModifier(NumEffectState& state)
  : state(state), state_orig(state)
{
  const Player attacker = P;
  //const Player defender = PlayerTraits<P>::opponent;

  for (int i = 0; i < Ptype_Variance; i++)
  {
    max_handed[i] =  std::min(2, state.countPiecesOnStand(attacker, ptype[i]));
    handed[i] = 0;
  }
  std::cerr << "HANDING: ";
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
  std::cerr << "HANDING: ";
  for (int j = 0; j < Ptype_Variance; j++)
  {
    for (int k = 0; k < handed[j]; k++)
    {
      std::cerr << ptype[j] << " ";
      state = NumEffectState(state.emulateHandPiece(attacker, defender, ptype[j]));
    }
  }
  return true;
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
populateAttackBackOraclePool(int pass_left)
{
#ifndef NO_AB_SIMULATION
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  if (pass_left < 0) return;

  const Position attack_king_position
    = state.template getKingPosition<attacker>();
  const bool under_attack
    = state.hasEffectBy<defender>(attack_king_position);
  if (!under_attack)
  {
    StateModifier<attacker> modifier(state);
    bool success;
    do
    {
      //TODO should doUndoMoveOrPass(PASS(P))
      path.pushMove(Move::PASS(P));
      state.changeTurn();
      const HashKey key = HashKey::calcHash(state);  
      PdNtesukiRecord *record_child = table.find(key);

      unsigned int table_size_diff = 0;
      if (record_child &&
	  record_child->getValue<defender>(pass_left).isFinal())
      {
	result = record_child->getValue<defender>(pass_left);
      }
      else
      {
	unsigned int table_size_start = table.size();
	ntesuki_assert(state.getTurn() == defender);
	attack<defender>(key, 1000, 1000,
			 pass_left, 0, 0);
	table_size_diff = table.size() - table_size_start;
      }
      path.popMove(Move::PASS(P));

      std::cerr << result << "\t" << table_size_diff << "\n";

      success = result.isCheckmateSuccess();
      if (success)
      {
	attackBackOraclePool.addSuccess(pass_left, key);
	attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						  table_size_diff);
      }
      else if (result.isCheckmateFail())
      {
	attackBackOraclePool.addFail(pass_left, key);
	attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					       table_size_diff);
      }
    }
    while(modifier.next(success));
  }
  else
  {
    std::cerr << "CANNOT PASS\t";
    const HashKey key = HashKey::calcHash(state);  

    unsigned int table_size_start = table.size();
    ntesuki_assert(state.getTurn() == attacker);
    defense<attacker>(key, 1000, 1000,
		      pass_left,
		      Position::STAND(), 0, 0);

    unsigned int table_size_diff = table.size() - table_size_start;
    std::cerr << result << "\t" << table_size_diff << "\n";
    if (result.isCheckmateSuccess())
    {
      attackBackOraclePool.addSuccess(pass_left, key);
      attack_back_estimated_disproof = std::min(attack_back_estimated_disproof,
						table_size_diff);
    }
    else if (result.isCheckmateFail())
    {
      attackBackOraclePool.addFail(pass_left, key);
      attack_back_estimated_proof = std::min(attack_back_estimated_proof,
					     table_size_diff);
    }
  }
#endif
#if 0
  if (ProofDisproof::BigProofNumber == attack_back_estimated_proof)
  {
    attack_back_estimated_proof = 150;
  }
  if (ProofDisproof::BigProofNumber == attack_back_estimated_disproof)
  {
    attack_back_estimated_disproof = 1000;
  }
#else
  attack_back_estimated_proof = 150;
  attack_back_estimated_disproof = 1;
#endif
  std::cerr << "attack_back_estimated_proof "
	    << attack_back_estimated_proof << "\n";
  std::cerr << "attack_back_estimated_disproof "
	    << attack_back_estimated_disproof << "\n";
  ntesuki_assert(state.getTurn() == P);
}


template <Player P>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  for (passLimit = 0;
       !result.isCheckmateSuccess()
	 && passLimit < maxPass;
       ++passLimit)
  {
    populateAttackBackOraclePool<P>(passLimit - 1);
    result = ProofDisproof::Bottom();

    if (verbose) std::cerr << "passlimit\t" << passLimit << "...";

    if (attacker == state.getTurn())
    {
      attack<attacker>(key, INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		       passLimit, 0, 0);
    }
    else//P != attacker
    {
      if (0 == passLimit)
      {
	const Position defense_king_position
	  = state.template getKingPosition<defender>();
	const bool under_attack
	  = state.hasEffectBy<attacker>(defense_king_position);
	if (!under_attack)
	{
	  if (verbose) std::cerr << "No Check" << std::endl;
	  continue;
	}
      }
      defense<defender>(key, INITIAL_PROOF_LIMIT,
			INITIAL_DISPROOF_LIMIT,
			passLimit,
			Position::STAND(),
			0, 0);
    }
    ntesuki_assert(table.isConsistent<attacker>(key, state));
    if (verbose) std::cerr << result << std::endl;
    if (result.isCheckmateSuccess()) return passLimit;

    ntesuki_assert(result.isCheckmateFail());
  }//for
  ntesuki_assert(passLimit == maxPass);

  return NtesukiNotFound;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
