/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"

using namespace osl;
using namespace osl::ntesuki;

//#define NO_SIMULATION
#define USE_HESTIMATOR
#define NTESUKI_DEBUG 0

#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(getTable<attacker>().isConsistent(key, state));\
  if (record->getPdNtesukiResult(pass_left).proof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getPdNtesukiResult(pass_left).disproof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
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
  const HashKey& key, key_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationAttack(Search& simulator,
		       const HashKey& key,
		       const HashKey& key_orig,
		       unsigned int pass_left,
		       int distance,
		       bool& simulation_result)
    : simulator(simulator), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position p)
  {
    simulation_result = simulator.template
      startFromDefenseDisproof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance, p);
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
  const HashKey& key, key_orig;
  unsigned int pass_left;
  int distance;
  bool& simulation_result;

public:
  CallSimulationDefense(Search& simulator,
			const HashKey& key,
			const HashKey& key_orig,
			unsigned int pass_left,
			int distance,
			bool& simulation_result)
    : simulator(simulator), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance),
      simulation_result(simulation_result)
  {
  }
	
  void operator()(Position p)
  {
    simulation_result = simulator.template
      startFromAttackProof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance);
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
    table_black(table_limit, BLACK, verbose),
    table_white(table_limit, WHITE, verbose),
    simulator(state, gam, gdm, path, table_black, table_white, verbose),
    blockByAttackBack(0), blockByPass(0)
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
	      << table_black.size() + table_white.size()
	      << "/" << node_count
	      << "/" << read_node_limit << "\n";
  }
}

template <Player P>
PdNtesukiTable& 
osl::ntesuki::NtesukiSearcher::
getTable()
{
  return (P == BLACK) ? table_black : table_white;
}

PdNtesukiTable& 
osl::ntesuki::NtesukiSearcher::
getTableSlow(Player P)
{
  return (P == BLACK) ? table_black : table_white;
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
#if NTESUKI_DEBUG
  std::cerr << "A<" << pass_left
	    << "> "<< distance
	    << "\t" << proof_limit
	    << "/"  << disproof_limit
	    << "\t" << key << "\n";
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
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool is_check
    = state.hasEffectBy(P, defense_king_position);
  ntesuki_assert (!is_check);
#endif
  ntesuki_assert(pass_left >= 0);

  PdNtesukiRecord *record = getTable<attacker>().allocate(key, distance);
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());
  
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getPdNtesukiResult(pass_left).proof() >= proof_limit)
      || (record->getPdNtesukiResult(pass_left).disproof() >= disproof_limit))
  {
    result = record->getPdNtesukiResult(pass_left);
    RETURN;
  }

  /* 結果を Hash に格納
   */
  ntesuki_assert(proof_limit > 0);
  ntesuki_assert(disproof_limit > 0);
  result = ProofDisproof(proof_limit, disproof_limit);
  record->setPdNtesukiResult(pass_left, result);

  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, gam, pass_left);
    CATCH_DFPN;
    if (record->getPdNtesukiResult(0).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }
  NtesukiMoveList& moves = record->moves;

  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    //force search of less ntesuki
    if (!record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      TRY_DFPN;
      attack<P>(key, proof_limit, disproof_limit,
		pass_left - 1, distance, non_checkmove_count);
      CATCH_DFPN;
    }
    else
    {
      result = record->getPdNtesukiResult(pass_left - 1);
    }

    if (result.isCheckmateSuccess())
    {
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(record->getBestMove(pass_left - 1),
			  pass_left);
      CATCH_DFPN;
      RETURN;
    }
    else if (!result.isCheckmateFail())
    {
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
  }
  /* 攻め手がなくなる→失敗 */
  if (moves.empty())
  {
    result = ProofDisproof::NoCheckmate();
    record->setPdNtesukiResult(pass_left, result);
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

    for (size_t i = 0; i < moves.size(); ++i)
    {
      NtesukiMove& move = moves[i];
      if (move.isCheckmateFail(pass_left)) continue;

      if (!move.isCheck() && 0 == pass_left) continue;

      unsigned int proof = 1;
      unsigned int disproof = 1;

      bool is_old = false;
      const HashKey key_child = key.newHashWithMove(move.getMove());
      PdNtesukiRecord *record_child = move.getRecord();
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
	move.setRecord(record_child);
      }
      else
      {
	ntesuki_assert(record_child == getTable<attacker>().find(key.newHashWithMove(move.getMove())));
      }

      if (record_child)
      {
	ntesuki_assert(move.getRecord());
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  loop = true;
	  continue;
	}
	
	proof = record_child->getPdNtesukiResult(pass_left).proof();
	disproof = record_child->getPdNtesukiResult(pass_left).disproof();

	if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail(pass_left);

	  continue;
	}
	else if (0 == proof)//詰み
	{
	  if (0 == pass_left &&
	      record_child->getPdNtesukiResult(pass_left).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail(pass_left);
	    continue;
	  }
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  result = ProofDisproof::Checkmate();
	  move.setCheckmateSuccess(pass_left);
	  record->setPdNtesukiResult(pass_left, result);
	  TRY_DFPN;
	  record->setBestMove(move, pass_left);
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
      if (!move.isCheck())
      {
	//proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, proof, 100);
	proof += 15;//KOKO_CH
      }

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
	record->setPdNtesukiResult(pass_left, result);
	RETURN;
      }
      if (loop) /* ループがあった */
      {
	result = ProofDisproof::LoopDetection();
	record->setPdNtesukiResult(pass_left, result);
	RETURN;
      }
      else /* 全ての手が普通に反証された */
      {
	result = ProofDisproof::NoCheckmate();
	record->setPdNtesukiResult(pass_left, result);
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
      record->setPdNtesukiResult(pass_left, result);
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

    PdNtesukiRecord *record_child = best_move->getRecord();
    if (!record_child)
    {
      record_child = getTable<attacker>().find(key_child);
      best_move->setRecord(record_child);
    }

    if (0 == pass_left &&
	result.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      best_move->setCheckmateFail(pass_left);
      result = ProofDisproof::PawnCheckmate();
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      best_move->setCheckmateSuccess(pass_left);
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      ntesuki_assert(best_move->getRecord());
      record->setBestMove(*best_move, pass_left);
      CATCH_DFPN;
      RETURN;
    }
    else if (result.isCheckmateFail())
    {
      best_move->setCheckmateFail(pass_left);
#ifndef NO_SIMULATION
      const HashKey key_best = key.newHashWithMove(best_move->getMove());
      for (size_t i = 0; i < moves.size(); ++i)
      {
	NtesukiMove& move = moves[i];
	if ((0 == pass_left) && !move.isCheck())
	  continue;
	if (move.isCheck() ^ best_move->isCheck())
	  continue;

	const HashKey key_child = key.newHashWithMove(move.getMove());
	PdNtesukiRecord *record_child = move.getRecord();
	if (!record_child)
	{
	  record_child = getTable<attacker>().find(key_child);
	  move.setRecord(record_child);
	}

	if (record_child &&
	    record_child->getPdNtesukiResult(pass_left).isFinal())
	  continue;

	bool simulation_result;
	CallSimulationAttack<NtesukiSimulationSearcher, P> helper(simulator,
								  key_child,
								  key_best,
								  pass_left,
								  distance + 1,
								  simulation_result);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;

	if (!record_child)
	{
	  record_child = getTable<attacker>().find(key_child);
	  move.setRecord(record_child);
	}
	ntesuki_assert(move.getRecord());
      }
#endif
    }
  }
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
#if NTESUKI_DEBUG
  std::cerr << "D<" << pass_left
	    << "> " << distance
	    << "\t" << proof_limit
	    << "/"  << disproof_limit
	    << "\t" << key
	    << "\n";
#endif

  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  const Position defense_king_position
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
  ntesuki_assert(under_attack || (pass_left > 0));

#ifndef NDEBUG
  const Position attack_king_position
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalid_state
    = state.hasEffectBy(P, attack_king_position);
  ntesuki_assert(!invalid_state);
#endif

  ++node_count;
  if (node_count > read_node_limit || (*stop_flag))
  {
    throw ReadNodeLimit();
  }

  PdNtesukiRecord* record = getTable<attacker>().allocate(key, distance);
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getPdNtesukiResult(pass_left).proof() >= proof_limit)
      || (record->getPdNtesukiResult(pass_left).disproof() >= disproof_limit))
  {
    result = record->getPdNtesukiResult(pass_left);
    RETURN;
  }
  result = ProofDisproof(proof_limit, disproof_limit);
  record->setPdNtesukiResult(pass_left, result);

  /* n が少ないときの結果を参照
   * - when n equals 0, this node is disproven unless is under attack
   */
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    if (!record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      TRY_DFPN;
      defense<P>(key, proof_limit, disproof_limit,
		 pass_left - 1, last_to, distance, non_checkmove_count);
      CATCH_DFPN;
    }
    else
    {
      result = record->getPdNtesukiResult(pass_left - 1);
    }

    if (!result.isCheckmateFail())
    {
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
  }

  /* 通常の手生成
   */
  if (record->needMoveGeneration())
  {
    record->setUpDefenseNode<P>(state, gdm, under_attack, last_to);
  }
  NtesukiMoveList& moves = record->moves;

  if (moves.empty())
  {
    result = ProofDisproof::NoEscape();
    record->setPdNtesukiResult(pass_left, result);
    RETURN;
  }

  ntesuki_assert(!moves.empty());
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

    for (size_t i = 0; i < moves.size(); ++i)
    {
      NtesukiMove& move = moves[i];
      if (move.isCheckmateSuccess(pass_left)) continue;

      unsigned int proof = move.getProof();
      unsigned int disproof = move.getDisproof();

      bool is_old = false;
      PdNtesukiRecord *record_child = NULL;

      /* 通常の手を調べる */
      if (move.isNormal())
      {
	const HashKey key_child = key.newHashWithMove(move.getMove());
#if 1
	record_child = move.getRecord();
	if (!record_child)
	{
	  record_child = getTable<attacker>().find(key_child);
	  move.setRecord(record_child);
	}
#else
	record_child = getTable<attacker>().find(key_child);
#endif
	if (record_child)
	{
	  if (record_child->isVisited())
	  {
	    /* ループ発見 */
	    result = ProofDisproof::LoopDetection();
	    move.setCheckmateFail(pass_left);
	    record->setPdNtesukiResult(pass_left, result);
	    TRY_DFPN;
	    record->setBestMove(move, pass_left);
	    CATCH_DFPN;
	    RETURN;
	  }

	  proof    = record_child->getPdNtesukiResult(pass_left).proof();
	  disproof = record_child->getPdNtesukiResult(pass_left).disproof();
	  if (0 == proof)//詰み
	  {
	    ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	    move.setCheckmateSuccess(pass_left);
	    continue;
	  }
	  else if (0 == disproof)//不詰み
	  {
	    ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	    result = record_child->getPdNtesukiResult(pass_left);
	    move.setCheckmateFail(pass_left);
	    record->setPdNtesukiResult(pass_left, result);
	    TRY_DFPN;
	    record->setBestMove(move, pass_left);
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
      
#if 1
	record_child = move.getRecord();
      	if (!record_child)
	{
	  record_child = getTable<attacker>().find(key_child);
	  move.setRecord(record_child);
	}
#else
	record_child = getTable<attacker>().find(key_child);
#endif

	if (record_child)
	{
	  if (record_child->isVisited())
	  {
	    ++blockByPass;
	    result = ProofDisproof::LoopDetection();
	    move.setCheckmateFail(pass_left);
	    record->setPdNtesukiResult(pass_left, result);
	    TRY_DFPN;
	    record->setBestMove(move, pass_left);
	    CATCH_DFPN;
	    RETURN;
	  }

	  proof    = record_child->getPdNtesukiResult(pass_left - 1).proof();
	  disproof = record_child->getPdNtesukiResult(pass_left - 1).disproof();

	  if (0 == proof)//詰み
	  {
	    move.setCheckmateSuccess(pass_left);
	    continue;
	  }
	  else if (0 == disproof)//不詰み
	  {
	    ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	    result = record_child->getPdNtesukiResult(pass_left - 1);
	    move.setCheckmateFail(pass_left);
	    record->setPdNtesukiResult(pass_left, result);
	    TRY_DFPN;
	    record->setBestMove(move, pass_left);
	    CATCH_DFPN;
	    RETURN;
	  }
	}//has record
      }//pass

      /* 反撃の手を調べる */
      else if (move.isAttackBack())
      {
	ntesuki_assert(pass_left > 0);
#if 1
	record_child = move.getRecord();
	if (!record_child)
	{
	  record_child = getTable<defender>().find(key);
	  move.setRecord(record_child);
	}
#else
	record_child = getTable<defender>().find(key);
#endif
	if (record_child)
	{
	  if (record_child->isVisited())
	  {
	    ++blockByAttackBack;
	    result = ProofDisproof::LoopDetection();
	    record->setPdNtesukiResult(pass_left, result);
	    RETURN;
	  }

	  proof    = record_child->getPdNtesukiResult(pass_left - 1).disproof();
	  disproof = record_child->getPdNtesukiResult(pass_left - 1).proof();

	  if (0 == proof)//詰み
	  {
	    move.setCheckmateSuccess(pass_left);
	    continue;
	  }
	  else if (0 == disproof)//不詰み
	  {
	    ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	    result = ProofDisproof::AttackBack();
	    record->setPdNtesukiResult(pass_left, result);
	    RETURN;
	  }
	  proof += 00;//KOKO_CH
	}//has record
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
	best_move = &(moves[i]);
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
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
    ntesuki_assert((disproof_child != 0)  ^
		   (sum_proof >= ProofDisproof::PROOF_LIMIT));

    if (0 == sum_proof)/* we only have older children */
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }
    
    if ((disproof_limit <= disproof_child) ||
	(proof_limit <= sum_proof))
    {
      result = ProofDisproof(sum_proof, disproof_child);
      record->setPdNtesukiResult(pass_left, result);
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
#if 1
      PdNtesukiRecord *record_child = best_move->getRecord();
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
	best_move->setRecord(record_child);
      }
#endif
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

#if 1
      PdNtesukiRecord *record_child = best_move->getRecord();
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
	best_move->setRecord(record_child);
      }
#endif
    }
    /* 反撃を試す */
    else if (best_move->isAttackBack())
    {
      ntesuki_assert(pass_left > 0);
      TRY_DFPN;
      // notice that the proof and disproof number is swapped here
      attack<P>(key, disproof_child, proof_child,
		pass_left - 1, distance, 0);
      CATCH_DFPN;

#if 1
      PdNtesukiRecord *record_child = best_move->getRecord();
      if (!record_child)
      {
	record_child = getTable<defender>().find(key);
	best_move->setRecord(record_child);
      }
#endif

      if (0 == result.proof())
      {
	//attack back success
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
      record->setPdNtesukiResult(pass_left, result);
      best_move->setCheckmateFail(pass_left);
      TRY_DFPN;
      record->setBestMove(*best_move, pass_left);
      CATCH_DFPN;
      RETURN;
    }
    else if (result.isCheckmateSuccess())
    {
      best_move->setCheckmateSuccess(pass_left);
#ifndef NO_SIMULATION
      //if (!best_move->isAttackBack())
      if (best_move->isPass())
      {
	const HashKey key_best = key.newHashWithMove(best_move->getMove());
	for (size_t i = 0; i < moves.size(); ++i)
	{
	  NtesukiMove& move = moves[i];
	  if (!move.isValid())
	  {
	    continue;
	  }

	  const HashKey key_child = key.newHashWithMove(move.getMove());
#if 1
	  PdNtesukiRecord *record_child = move.getRecord();
	  if (!record_child)
	  {
	    record_child = getTable<attacker>().find(key_child);
	    move.setRecord(record_child);
	  }
#else
	  PdNtesukiRecord *record_child = getTable<attacker>().find(key_child);
#endif
	  if (record_child)
	  {
	    if(record_child->getPdNtesukiResult(pass_left).isFinal())
	    {
	      ntesuki_assert(record_child->getPdNtesukiResult(pass_left).isCheckmateSuccess());
	      continue;
	    }
	    ntesuki_assert(record_child->getBestMove(pass_left).isInvalid());
	  }

	  bool simulation_result;
	  CallSimulationDefense<NtesukiSimulationSearcher, P> helper(simulator,
								     key_child,
								     key_best,
								     pass_left,
								     distance + 1,
								     simulation_result);
	  TRY_DFPN;
	  ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	  CATCH_DFPN;

#if 1
	  if (!record_child)
	  {
	    record_child = getTable<attacker>().find(key_child);
	    move.setRecord(record_child);
	  }
	  ntesuki_assert(move.getRecord());
#endif
	}
      }
#endif
    }
  }
}

template <Player Attacker>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const HashKey key = HashKey::calcHash(state);
  result = ProofDisproof::Bottom();

  for (passLimit = 0;
       !result.isCheckmateSuccess()
	 && passLimit < maxPass;
       ++passLimit)
  {
    if (verbose) std::cerr << "passlimit\t" << passLimit << "...";

    if (Attacker == state.getTurn())
    {
      attack<Attacker>(key, INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		       passLimit, 0, 0);
    }
    else//P != attacker
    {
      if (0 == passLimit)
      {
	const Position defense_king_position
	  = state.template getKingPosition<PlayerTraits<Attacker>::opponent>();
	const bool under_attack
	  = state.hasEffectBy(Attacker, defense_king_position);
	if (!under_attack)
	{
	  if (verbose) std::cerr << "No Check" << std::endl;
	  continue;
	}
      }
      defense<PlayerTraits<Attacker>::opponent>(key, INITIAL_PROOF_LIMIT,
						INITIAL_DISPROOF_LIMIT,
						passLimit,
						Position::STAND(),
						0, 0);
    }
    ntesuki_assert(getTableSlow(state.getTurn()).isConsistent(key, state));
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
