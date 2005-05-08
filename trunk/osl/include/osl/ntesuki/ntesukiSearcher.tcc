/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/libertyEstimator.h"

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
  unsigned int proofLimit, disproofLimit, passLeft;
  Search* searcher;
  const HashKey& key;
  int distance;
  int non_checkmove_count;
public:
  AttackHelper(Search* searcher,
	       const HashKey& key,
	       unsigned int proofLimit,
	       unsigned int disproofLimit,
	       unsigned int passLeft,
	       int distance,
	       int non_checkmove_count)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), key(key),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (key, proofLimit, disproofLimit, passLeft, p, distance, non_checkmove_count);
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

public:
  CallSimulationAttack(Search& simulator,
		       const HashKey& key,
		       const HashKey& key_orig,
		       unsigned int pass_left,
		       int distance)
    : simulator(simulator), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {
  }
	
  void operator()(Position p)
  {
    simulator.template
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
  unsigned int proofLimit, disproofLimit, passLeft;
  Search* searcher;
  const HashKey& key;
  int distance;
  int non_checkmove_count;
public:
  DefenseHelper(Search* searcher,
		const HashKey& key,
		unsigned int proofLimit,
		unsigned int disproofLimit,
		unsigned int passLeft,
		int distance,
		int non_checkmove_count)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), key(key),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (key, proofLimit, disproofLimit, passLeft, distance, non_checkmove_count);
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

public:
  CallSimulationDefense(Search& simulator,
			const HashKey& key,
			const HashKey& key_orig,
			unsigned int pass_left,
			int distance)
    : simulator(simulator), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {
  }
	
  void operator()(Position p)
  {
    simulator.template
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
    checkmate_searcher(200000000),
    table_black(table_limit, BLACK, verbose),
    table_white(table_limit, WHITE, verbose),
    simulator(state, gam, gdm, path, table_black, table_white, checkmate_searcher, verbose),
    blockByAttackBack(0), blockByPass(0)
{
  if (this->maxPass > (int)PdNtesukiRecord::SIZE)
    this->maxPass = PdNtesukiRecord::SIZE;

  checkmate_searcher.setVerbose(verbose);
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
setUpAttackNode(PdNtesukiRecord *record, const HashKey& key, int pass_left)
{
  Move check_move;
  if (ImmediateCheckmate::hasCheckmateDrop<P>(state, check_move))
  {
    NtesukiMove ntesuki_move(check_move);
    ntesuki_move.setCheck();

    record->moves.push_back(ntesuki_move);
    TRY_DFPN;
    CATCH_DFPN;
    result = ProofDisproof::Checkmate();


    const HashKey key_child = key.newHashWithMove(check_move);
    PdNtesukiRecord *record_child = getTable<P>().allocate(key_child, check_move.to(), 1/* distance + 1 */);

    record->setPdNtesukiResult(pass_left, result);
    TRY_DFPN;
    record->setBestMove(ntesuki_move, pass_left);
    CATCH_DFPN;
    record_child->setPdNtesukiResult(pass_left, ProofDisproof::NoEscape());
    ntesuki_assert(record_child->getPdNtesukiResult(pass_left) == ProofDisproof::NoEscape());
    return;
  }
  gam->generateSlow(P, state, record->moves);
  for (size_t i = 0; i < record->moves.size(); ++i)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::attackH(P, state, record->moves[i].getMove(),
					 proof, disproof);
    
    record->moves[i].setHEstimates(proof, disproof);
  }
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
attack(const HashKey& key,
       unsigned int proofLimit, unsigned int disproofLimit,
       const int pass_left, unsigned short distance,
       int non_checkmove_count)
{
  const Player attacker = P;
#if NTESUKI_DEBUG
  std::cerr << "A<" << pass_left
	    << "> "<< distance
	    << "\t" << proofLimit
	    << "/"  << disproofLimit
	    << "\t" << key << "\n";
#endif

  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proofLimit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  ++node_count;
  if (node_count > read_node_limit || (*stop_flag))
  {
    throw ReadNodeLimit();
  }


  /* 敵玉に王手がかかっているか調べる
   *  (this should only happen after a pass after a check)
   */
#ifndef NDEBUG
  const Position defense_king_position
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool is_check
    = state.hasEffectBy(P, defense_king_position);
  ntesuki_assert (!is_check);
#endif
  ntesuki_assert(pass_left >= 0);

  PdNtesukiRecord *record = getTable<attacker>().allocate(key, Position::STAND(), distance);
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());
  
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getPdNtesukiResult(pass_left).proof() >= proofLimit)
      || (record->getPdNtesukiResult(pass_left).disproof() >= disproofLimit))
  {
    result = record->getPdNtesukiResult(pass_left);
    RETURN;
  }

  /* 結果を Hash に格納
   */
  ntesuki_assert(proofLimit > 0);
  ntesuki_assert(disproofLimit > 0);
  result = ProofDisproof(proofLimit, disproofLimit);
  record->setPdNtesukiResult(pass_left, result);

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
      attack<P>(key, proofLimit, disproofLimit,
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
      record->setBestMove(record->getBestMove(pass_left - 1),
			  pass_left);
      RETURN;
    }
    else if (!result.isCheckmateFail())
    {
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
  }
  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration())
  {
    setUpAttackNode<P>(record, key, pass_left);
    if (record->getPdNtesukiResult(0).isCheckmateSuccess())
    {
#ifndef NDEBUG
      const HashKey key_child = key.newHashWithMove(record->getBestMove(pass_left).getMove());
      PdNtesukiRecord *record_child = getTable<attacker>().find(key_child, Position::STAND());
      ntesuki_assert(record_child->getPdNtesukiResult(pass_left) == ProofDisproof::NoEscape());
#endif
      RETURN;
    }
  }
  const NtesukiMoveList& moves = record->moves;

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
      const NtesukiMove move = moves[i];
      if (!move.isCheck())
      {
	if (0 == pass_left) continue;
	else if (non_checkmove_count > 0)
	{
	  depthlimit_cut = true;
	  continue;
	}
      }


      unsigned int proof = 1;
      unsigned int disproof = 1;

      bool is_old = false;
      const HashKey key_child = key.newHashWithMove(move.getMove());

      PdNtesukiRecord *record_child =
	getTable<attacker>().find(key_child, move.to());

      if (record_child)
      {
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  loop = true;
	  continue;
	}
	else if(move.isPawnDropCheckmate())
	{
	  continue;
	}

	proof = record_child->getPdNtesukiResult(pass_left).proof();
	disproof = record_child->getPdNtesukiResult(pass_left).disproof();

	if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  continue;
	}
	else if (0 == proof)//詰み
	{
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  result = ProofDisproof::Checkmate();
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
	best_move = &(record->moves[i]);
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

    if ((proofLimit <= min_proof) ||
	(disproofLimit <= sum_disproof))
    {
      result = ProofDisproof(min_proof, sum_disproof);
      ntesuki_assert(!result.isFinal());
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }

    proof_child = std::min(proofLimit, proof_child2 + 1);
    ntesuki_assert(disproofLimit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproofLimit, disproof_child) - sum_disproof;

    int non_checkmove_count_child = non_checkmove_count;
    if (!best_move->isCheck()) ++non_checkmove_count_child;
    AttackHelper<NtesukiSearcher, P> helper(this,
					    key.newHashWithMove(best_move->getMove()),
					    proof_child,
					    disproof_child,
					    pass_left,
					    distance + 1,
					    non_checkmove_count_child);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
    CATCH_DFPN;

    if (0 == pass_left &&
	result.isPawnDropFoul(best_move->getMove()))
    {
      best_move->setPawnDropCheckmate();
      result = ProofDisproof::PawnCheckmate();
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(best_move->getMove(), pass_left);
      CATCH_DFPN;
      RETURN;
    }
#ifndef NO_SIMULATION
    else if (result.isCheckmateFail())
    {
      const HashKey key_best = key.newHashWithMove(best_move->getMove());
      for (size_t i = 0; i < moves.size(); ++i)
      {
	const NtesukiMove move = moves[i];
	if ((0 == pass_left) && !move.isCheck())
	  continue;

	const HashKey key_child = key.newHashWithMove(move.getMove());
	PdNtesukiRecord *record_child = getTable<attacker>().find(key_child, move.to());

	if (record_child)
	{
	  if (record_child->getPdNtesukiResult(pass_left).isFinal())
	    continue;
	  ntesuki_assert(!record_child->getPdNtesukiResult(pass_left).isFinal());
	}

	CallSimulationAttack<NtesukiSimulationSearcher, P> helper(simulator,
								  key_child,
								  key_best,
								  pass_left,
								  distance + 1);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;
      }
    }
#endif

  }
}

/* ===================
 * Defense
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
setUpDefenseNode(PdNtesukiRecord *record, const Position& last_to)
{
  gdm->generateSlow(P, state, record->moves, last_to);
  for (size_t i = 0; i < record->moves.size(); ++i)
  {
    unsigned int proof, disproof;
    checkmate::LibertyEstimator::defenseH(PlayerTraits<P>::opponent,
					  state,
					  record->moves[i].getMove(),
					  proof,
					  disproof);
    record->moves[i].setHEstimates(proof, disproof);
  }
}

template <Player P>
bool osl::ntesuki::NtesukiSearcher::
hasAttackBack (int pass_left,
	       const HashKey& key,
	       PdNtesukiRecord* record,
	       int node_limit)
{
  if (pass_left > 0)
  {
    Move attack_back;
    AttackOracleAges oracle_age;
    bool checkmate = checkmate_searcher.
      template isWinningState<P>(node_limit,
				 state, key, path,
				 attack_back, oracle_age);
    if (checkmate)
    {
      ++blockByAttackBack;
      result = ProofDisproof::AttackBack();
      record->setPdNtesukiResult(pass_left, result);
      return true;
    }
  }
  return false;
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
defense(const HashKey& key, unsigned int proofLimit, unsigned int disproofLimit,
	int pass_left, Position last_to, unsigned short distance,
	int non_checkmove_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
#if NTESUKI_DEBUG
  std::cerr << "D<" << pass_left
	    << "> " << distance
	    << "\t" << proofLimit
	    << "/"  << disproofLimit
	    << "\t" << key
	    << "\n";
#endif

  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proofLimit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  const Position defense_king_position
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
  ntesuki_assert(under_attack || (pass_left > 0));

  const Position attack_king_position
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
#ifndef NDEBUG
  const bool invalid_state
    = state.hasEffectBy(P, attack_king_position);
  ntesuki_assert(!invalid_state);
#endif

  ++node_count;
  if (node_count > read_node_limit || (*stop_flag))
  {
    throw ReadNodeLimit();
  }

  PdNtesukiRecord* record = getTable<attacker>().allocate(key, last_to, distance);
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  record->distance = distance < record->distance ? distance : record->distance;

  if ((record->getPdNtesukiResult(pass_left).proof() >= proofLimit)
      || (record->getPdNtesukiResult(pass_left).disproof() >= disproofLimit))
  {
    result = record->getPdNtesukiResult(pass_left);
    RETURN;
  }
  result = ProofDisproof(proofLimit, disproofLimit);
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
      defense<P>(key, proofLimit, disproofLimit,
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

#if 0
  /* ここで、受け方が反撃の即詰がないか調べる
   */
  if (hasAttackBack<P>(pass_left, key, record, 100))
  {
    RETURN;
  }
#endif

  /* ここでパスをしてみる
   * - if under_attack, we don't have to pass, as pass is
   *   an illegal move.
   * - also, we should be under attack when pass_left = 0,
   *   so we don't have to mark out that special case either
   */
  if (!under_attack)
  {
    ntesuki_assert(pass_left > 0);
    const NtesukiMove pass = NtesukiMove(Move::PASS(P));
    const HashKey key_pass = key.newHashWithMove(pass.getMove());

    PdNtesukiRecord *record_pass =
      getTable<attacker>().find(key_pass, Position::STAND());

    if (record_pass && record_pass->isVisited())
    {
      ++blockByPass;
      result = ProofDisproof::LoopDetection();
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(pass, pass_left);
      CATCH_DFPN;
      RETURN;
    }

    //Try pass
    if (record_pass && record_pass->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      result = record_pass->getPdNtesukiResult(pass_left - 1);
    }
    else
    {
      DefenseHelper<NtesukiSearcher, P> helper(this,
					       key.newHashWithMove(pass.getMove()),
					       proofLimit,
					       disproofLimit,
					       pass_left - 1,
					       distance + 1,
					       non_checkmove_count);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass.getMove(), helper);
      CATCH_DFPN;
    }

    //And the result
    if (!result.isCheckmateSuccess())
    {
      if (result.isCheckmateFail())
      {
	++blockByPass;
	TRY_DFPN;
	record->setBestMove(pass, pass_left);
	CATCH_DFPN;
      }
    
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
  }
  else
  {
    //pass_left is zero
    ntesuki_assert(under_attack);
  }

  /* ここで、受け方が反撃の即詰がないか調べる
   *  - ここでは単純なものがないか調べる
   */
  if (hasAttackBack<P>(pass_left, key, record, 100))
  {
    RETURN;
  }

  /* 通常の手生成
   */
  if (record->needMoveGeneration())
  {
    setUpDefenseNode<P>(record, last_to);
  }
  const NtesukiMoveList& moves = record->moves;

  if (moves.empty())
  {
    result = ProofDisproof::NoEscape();
    record->setPdNtesukiResult(pass_left, result);
    RETURN;
  }

  ntesuki_assert(!moves.empty());
  /*
   * 受ける手の実行
   */
  for (;;)
  {
    unsigned int min_disproof = ProofDisproof::BigProofNumber,
      sum_proof = 0,	//for non-old children
      max_proof = 0;	//for old children
    unsigned int disproof_child = ProofDisproof::BigProofNumber,
      disproof_child2 = ProofDisproof::BigProofNumber,
      proof_child     = ProofDisproof::BigProofNumber;
    NtesukiMove best_move = NtesukiMove(Move::INVALID());

    /* min_disproof, sum_proof, selectChild を実行
     */
    unsigned short min_old_child_age = SHRT_MAX;

    for (size_t i = 0; i < moves.size(); ++i)
    {
      const NtesukiMove move = moves[i];

      unsigned int proof = move.getProof();
      unsigned int disproof = move.getDisproof();
      bool is_old = false;

      const HashKey key_child = key.newHashWithMove(move.getMove());
      PdNtesukiRecord *record_child = getTable<attacker>().find(key_child, Position::STAND());

      if (record_child)
      {
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  result = ProofDisproof::LoopDetection();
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
	  continue;
	}
	else if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  result = record_child->getPdNtesukiResult(pass_left);
	  record->setPdNtesukiResult(pass_left, result);
	  TRY_DFPN;
	  record->setBestMove(move, pass_left);
	  CATCH_DFPN;
	  RETURN;
	}

	ntesuki_assert(INITIAL_PROOF_LIMIT <= proof ^ disproof != 0);
	is_old = (record_child->distance <= record->distance);
      }
      else
      {
      }


      min_disproof = std::min (disproof, min_disproof);
      if (!is_old)
      {
	sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
				      proof, sum_proof);
      }
      else
      {
	max_proof = std::max(proof, max_proof);

	ntesuki_assert(proof != 0);
	min_old_child_age = std::min(record_child->distance, min_old_child_age);
      }

      if (disproof < disproof_child)
      {
	best_move = move;
	disproof_child2 = disproof_child;
	disproof_child = disproof;
	proof_child = proof;
      }
      else if (disproof < disproof_child2)
      {
	disproof_child2 = disproof;
      }
    }//selectChild

    if (best_move.isInvalid())
    {
      /* ここで、受け方が反撃の即詰がないか調べる
       *  - 真面目に調べる
       */
      if (hasAttackBack<P>(pass_left, key, record, 1000))
      {
	RETURN;
      }

      result = ProofDisproof::Checkmate();
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }

    ntesuki_assert((min_disproof != 0)  ^
		   (sum_proof >= ProofDisproof::PROOF_LIMIT));

    if (0 == sum_proof)/* we only have older children */
    {
      sum_proof = max_proof;
      record->distance = min_old_child_age;
    }

    if ((disproofLimit <= min_disproof) ||
	(proofLimit <= sum_proof))
    {
      result = ProofDisproof(sum_proof, min_disproof);
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }

    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proofLimit, proof_child) - sum_proof;
    ntesuki_assert(proofLimit > sum_proof);// disproof_child
    disproof_child = std::min(disproofLimit, disproof_child2 + 1);

    DefenseHelper<NtesukiSearcher, P> helper(this,
					     key.newHashWithMove(best_move.getMove()),
					     proof_child,
					     disproof_child,
					     pass_left,
					     distance + 1,
					     non_checkmove_count);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move.getMove(), helper);
    CATCH_DFPN;
    if (result.isCheckmateFail())
    {
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(best_move, pass_left);
      CATCH_DFPN;
      RETURN;
    }
#ifndef NO_SIMULATION
    else if (result.isCheckmateSuccess())
    {
      const HashKey key_best = key.newHashWithMove(best_move.getMove());
      for (size_t i = 0; i < moves.size(); ++i)
      {
	const NtesukiMove move = moves[i];
	const HashKey key_child = key.newHashWithMove(move.getMove());
	PdNtesukiRecord *record_child = getTable<attacker>().find(key_child, move.to());

	if (record_child &&
	    (0 == record_child->getPdNtesukiResult(pass_left).proof()))
	{
	  continue;
	}

	if (record_child)
	{
	  ntesuki_assert(record_child->getBestMove(pass_left).isInvalid());
	}

	CallSimulationDefense<NtesukiSimulationSearcher, P> helper(simulator,
								   key_child,
								   key_best,
								   pass_left,
								   distance + 1);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;
      }
    }
#endif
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
						Position::STAND(), 0, 0);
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
