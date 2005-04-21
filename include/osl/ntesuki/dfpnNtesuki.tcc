/* dfpnNtesuki.h
 */
#include "osl/ntesuki/dfpnNtesuki.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"

using namespace osl;
using namespace osl::ntesuki;
using namespace osl::move_classifier;

//#define NO_SIMULATION

#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(table.isConsistent(key, state));\
  if ((*record)[pass_left].proof() == 0)\
    ntesuki_assert((*record)[pass_left].disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if ((*record)[pass_left].disproof() == 0)\
    ntesuki_assert((*record)[pass_left].proof() > ProofDisproof::PROOF_LIMIT);\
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

class 
osl::ntesuki::NtesukiSearcher::
KeyVector : public FixedCapacityVector<HashKey,Move::MaxUniqMoves>
{
public:
};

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
  KeyVector& keys;
public:
  AttackHelper(Search* searcher,
	       const HashKey& key,
	       unsigned int proofLimit,
	       unsigned int disproofLimit,
	       unsigned int passLeft,
	       int distance,
	       KeyVector& keys)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), key(key),
      distance(distance), keys(keys)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (key, proofLimit, disproofLimit, passLeft, p, distance, keys);
  }
}; // AttackHelper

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
  KeyVector& keys;
public:
  DefenseHelper(Search* searcher,
		const HashKey& key,
		unsigned int proofLimit,
		unsigned int disproofLimit,
		unsigned int passLeft,
		int distance,
		KeyVector& keys)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), key(key),
      distance(distance), keys(keys)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (key, proofLimit, disproofLimit, passLeft, distance, keys);
  }
};// DefenseHelper


/* ===================
 * Constructor / Destructor
 */
osl::ntesuki::NtesukiSearcher::
NtesukiSearcher(State& state,
		NtesukiAttackMoveGenerator *gam,
		NtesukiDefenseMoveGenerator *gdm,
		unsigned int table_limit,
		bool verbose,
		int maxPass)
  : state(state), gam(gam), gdm(gdm),
    node_count(0),
    maxPass(maxPass),  verbose(verbose),
    path(state.getTurn()), table(table_limit, state.getTurn(),verbose),
    checkmate_searcher(1000000),
    blockByAttackBack(0), blockByPass(0)
{
  checkmate_searcher.setVerbose(verbose);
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

/* ===================
 * Attack
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
setUpAttackNode(PdNtesukiRecord *record)
{
  gam->generateSlow(P, state, record->moves);
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
attack(const HashKey& key,
       unsigned int proofLimit, unsigned int disproofLimit,
       const int pass_left, unsigned short distance,
       const KeyVector& keys_to_try)
{
#if 0
  std::cerr << "A<" << pass_left
	    << "> "<< distance
	    << "\t" << proofLimit
	    << "/"  << disproofLimit
	    << "\t" << key << "\n";
#endif

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proofLimit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  ++node_count;
  if (node_count > read_node_limit)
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

  PdNtesukiRecord *record = table.allocate(key, Position::STAND(), distance);
  ntesuki_assert(!(*record)[pass_left].isFinal());
  ntesuki_assert(!record->isVisited());
#ifndef NO_SIMULATION
  if (!keys_to_try.empty())
  {
    NtesukiSimulationSearcher
      simulator(state, gam, gdm, table, path, checkmate_searcher,
		ntesukiCheckmateReason, verbose);

    for (size_t i = 0; i < keys_to_try.size(); ++i)
    {
      bool result_simulation = false;

      TRY_DFPN;
      result_simulation = simulator.template
	startFromAttackProof<P>(key, keys_to_try[i],
				pass_left, distance);
      CATCH_DFPN;

      if (result_simulation)
      {
	result = ProofDisproof::Checkmate();
	ntesuki_assert((*record)[pass_left].isCheckmateSuccess());
	RETURN;
      }
    }
    node_count += simulator.nodeCount();
  }
#endif
  
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  ntesuki_assert(record->isVisited());
  record->distance = distance < record->distance ? distance : record->distance;

  if (((*record)[pass_left].proof() >= proofLimit)
      || ((*record)[pass_left].disproof() >= disproofLimit))
  {
    result = (*record)[pass_left];
    RETURN;
  }

  /* 結果を Hash に格納
   */
  ntesuki_assert(proofLimit > 0);
  ntesuki_assert(disproofLimit > 0);
  result = ProofDisproof(proofLimit, disproofLimit);
  (*record)[pass_left] = result;

  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    //force search of less ntesuki
    if (!(*record)[pass_left - 1].isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      TRY_DFPN;
      attack<P>(key, proofLimit, disproofLimit, pass_left - 1, distance,
		keys_to_try);
      CATCH_DFPN;
    }
    else
    {
      result = (*record)[pass_left - 1];
    }

    if (!result.isCheckmateFail())
    {
      (*record)[pass_left] = result;
      RETURN;
    }
  }
  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration())
  {
    setUpAttackNode<P>(record);
  }
  const MoveVector& moves = record->moves;

  /* 攻め手がなくなる→失敗 */
  if (moves.empty())
  {
    result = ProofDisproof::NoCheckmate();
    (*record)[pass_left] = result;
    RETURN;
  }
  ntesuki_assert(record->isVisited());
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
    Move best_move = Move::INVALID();

    KeyVector keys;

    /* min_proof, sum_disproof, selectChild
     */
    bool loop = false;
    unsigned short min_old_child_age = SHRT_MAX;

    for (size_t i = 0; i < moves.size(); ++i)
    {
      if ((0 == pass_left) &&
	  (!PlayerMoveAdaptor<Check>::
	   isMember(state, moves[i]))) continue;

      unsigned int proof = 1;
      unsigned int disproof = 1;

      bool is_old = false;
      const HashKey key_child = key.newHashWithMove(moves[i]);

      PdNtesukiRecord *record_child =
	table.find(key_child, moves[i].to());

      if (record_child)
      {
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  loop = true;
	  continue;
	}
	else if(0 == pass_left &&
		(*record_child)[pass_left].isPawnDropFoul(moves[i]))
	{
	  continue;
	}

	proof = (*record_child)[pass_left].proof();
	disproof = (*record_child)[pass_left].disproof();

	if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  TRY_DFPN;
	  if (!ntesukiCheckmateReason.isInSimulation(key_child))
	    keys.push_back(key_child);
	  CATCH_DFPN;
	  continue;
	}
	else if (0 == proof)//詰み
	{
	  assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  result = ProofDisproof::Checkmate();
	  (*record)[pass_left] = result;
	  ntesukiCheckmateReason.proofByChildCache (key, pass_left, false);
	  TRY_DFPN;
	  record->setBestMove(moves[i]);
	  CATCH_DFPN;
	  RETURN;
	}

	ntesuki_assert(INITIAL_DISPROOF_LIMIT <= disproof ^ proof != 0);
	is_old = (record_child->distance <= record->distance);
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
	best_move = moves[i];
	proof_child2 = proof_child;
	proof_child = proof;
	disproof_child = disproof;
      }
      else if (proof < proof_child2)
      {
	proof_child2 = proof;
      }

    }//selectChild

    if (best_move.isInvalid())
    {
      if (loop) /* ループがあった */
      {
	result = ProofDisproof::LoopDetection();
	(*record)[pass_left] = result;
	RETURN;
      }
      else /* No Checkmate, disregarding loops */
      {
	result = ProofDisproof::NoCheckmate();
	(*record)[pass_left] = result;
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
      (*record)[pass_left] = result;
      RETURN;
    }

    proof_child = std::min(proofLimit, proof_child2 + 1);
    ntesuki_assert(disproofLimit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproofLimit, disproof_child) - sum_disproof;

    AttackHelper<NtesukiSearcher, P> helper(this,
					    key.newHashWithMove(best_move),
					    proof_child,
					    disproof_child,
					    pass_left,
					    distance + 1,
					    keys);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);
    CATCH_DFPN;

    if (0 == pass_left &&
	result.isPawnDropFoul(best_move))
    {
      result = ProofDisproof::PawnCheckmate();
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      (*record)[pass_left] = result;
      TRY_DFPN;
      record->setBestMove(best_move);
      CATCH_DFPN;
      ntesukiCheckmateReason.proofByDoUndo (key, pass_left, false);
      RETURN;
    }
    ntesuki_assert(record->isVisited());
  }
}

/* ===================
 * Defense
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
setUpDefenseNode(PdNtesukiRecord *record)
{
  gdm->generateSlow(P, state, record->moves);
}

template <Player P>
void osl::ntesuki::NtesukiSearcher::
defense(const HashKey& key, unsigned int proofLimit, unsigned int disproofLimit,
	int pass_left, Position last_to, unsigned short distance,
	const KeyVector& keys_to_try)
{
#if 0
  std::cerr << "D<" << pass_left
	    << "> " << distance
	    << "\t" << proofLimit
	    << "/"  << disproofLimit
	    << "\t" << key 
	    << "\n";
#endif

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proofLimit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  const Position defense_king_position
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);

  const Position attack_king_position
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
#ifndef NDEBUG
  const bool invalid_state
    = state.hasEffectBy(P, attack_king_position);
  ntesuki_assert(!invalid_state);
#endif

  ++node_count;
  if (node_count > read_node_limit)
  {
    throw ReadNodeLimit();
  }

  PdNtesukiRecord* record = table.allocate(key, last_to, distance);
  ntesuki_assert(!(*record)[pass_left].isFinal());
  ntesuki_assert(!record->isVisited());
#ifndef NO_SIMULATION
  if (!keys_to_try.empty())
  {
    NtesukiSimulationSearcher
      simulator(state, gam, gdm, table, path,
		checkmate_searcher, ntesukiCheckmateReason, verbose);

    for (size_t i = 0; i < keys_to_try.size(); ++i)
    {
      bool result_simulation = false;

      TRY_DFPN;
      result_simulation = simulator.template
	startFromDefenseDisproof<P>(key, keys_to_try[i],
				    pass_left, distance);
      CATCH_DFPN;

      if (result_simulation)
      {
	result = ProofDisproof::NoCheckmate();
	ntesuki_assert((*record)[pass_left].isCheckmateFail());
	RETURN;
      }
    }
    node_count += simulator.nodeCount();
  }
#endif

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  ntesuki_assert(record->isVisited());
  record->distance = distance < record->distance ? distance : record->distance;

  if (((*record)[pass_left].proof() >= proofLimit)
      || ((*record)[pass_left].disproof() >= disproofLimit))
  {
    result = (*record)[pass_left];
    ntesuki_assert(record->isVisited());
    RETURN;
  }
  result = ProofDisproof(proofLimit, disproofLimit);
  (*record)[pass_left] = result;

  /* n が少ないときの結果を参照
   * - when n equals 0, this node is disproven unless is under attack
   */
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    if (!(*record)[pass_left - 1].isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      TRY_DFPN;
      defense<P>(key, proofLimit, disproofLimit, pass_left - 1, last_to, distance,
		 keys_to_try);
      CATCH_DFPN;
    }
    else
    {
      result = (*record)[pass_left - 1];
    }

    if (!result.isCheckmateFail())
    {
      (*record)[pass_left] = result;
      RETURN;
    }
  }

  /* ここで、受け方が反撃の即詰がないか調べる
   */
  if (pass_left > 0)
  {
    Move attack_back;
    AttackOracleAges oracle_age;
    bool checkmate = checkmate_searcher.
      template isWinningState<P>(100000, state, key, path,
				 attack_back, oracle_age);
    if (checkmate)
    {
      ++blockByAttackBack;
      result = ProofDisproof::AttackBack();
      (*record)[pass_left] = result;
      ntesukiCheckmateReason.disproofByAttackBack (key, pass_left, false);
      RETURN;
    }
  }


  /* ここでパスをしてみる
   * - if under_attack, we don't have to pass, as pass is
   *   an illegal move.
   * - also, we should be under attack when pass_left = 0,
   *   so we don't have to mark out that special case either
   */
  if (!under_attack)
  {
    ntesuki_assert(pass_left > 0);
    const Move pass = Move::PASS(P);
    const HashKey key_pass = key.newHashWithMove(pass);

    PdNtesukiRecord *record_pass =
      table.find(key_pass, Position::STAND());

    if (record_pass && record_pass->isVisited())
    {
      ++blockByPass;
      result = ProofDisproof::LoopDetection();
      (*record)[pass_left] = result;
      ntesuki_assert(record->isVisited());
      record->setBestMove(pass);
      ntesukiCheckmateReason.disproofByLoop (key, pass_left, false);
      RETURN;
    }

    //Try pass
    if (record_pass && (*record_pass)[pass_left - 1].isFinal())
    {
      result = (*record_pass)[pass_left - 1];
    }
    else
    {
      KeyVector empty_keys;
      DefenseHelper<NtesukiSearcher, P> helper(this,
					       key.newHashWithMove(pass),
					       proofLimit,
					       disproofLimit,
					       pass_left - 1,
					       distance + 1,
					       empty_keys);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass, helper);
      CATCH_DFPN;
    }

    //And the result
    if (!result.isCheckmateSuccess())
    {
      if (result.isCheckmateFail())
      {
	++blockByPass;
	record->setBestMove(pass);
	ntesukiCheckmateReason.disproofByPass (key, pass_left, false);
      }
    
      (*record)[pass_left] = result;
      ntesuki_assert(record->isVisited());
      RETURN;
    }
  }
  else
  {
    //pass_left is zero
    ntesuki_assert(under_attack);
  }

  /* 通常の手生成
   */
  if (record->needMoveGeneration())
  {
    setUpDefenseNode<P>(record);
  }
  const MoveVector& moves = record->moves;

  if (moves.empty())
  {
    result = ProofDisproof::NoEscape();
    (*record)[pass_left] = result;
    ntesuki_assert(record->isVisited());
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
    Move best_move = Move::INVALID();

    /* min_disproof, sum_proof, selectChild を実行
     */
    unsigned short min_old_child_age = SHRT_MAX;

    KeyVector keys;
    //keys.push_back(key_pass);

    for (size_t i = 0; i < moves.size(); ++i)
    {
      unsigned int proof = 1;
      unsigned int disproof = 1;
      bool is_old = false;

      const HashKey key_child = key.newHashWithMove(moves[i]);
      PdNtesukiRecord *record_child = table.find(key_child, Position::STAND());

      if (record_child)
      {
	if (record_child->isVisited())
	{
	  /* ループ発見 */
	  result = ProofDisproof::LoopDetection();
	  (*record)[pass_left] = result;
	  ntesuki_assert(record->isVisited());
	  record->setBestMove(moves[i]);
	  ntesukiCheckmateReason.disproofByLoop (key, pass_left, false);
	  RETURN;
	}

	proof    = (*record_child)[pass_left].proof();
	disproof = (*record_child)[pass_left].disproof();
	if (0 == proof)//詰み
	{
	  ntesuki_assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  TRY_DFPN;
	  if (!ntesukiCheckmateReason.isInSimulation(key_child))
	    keys.push_back(key_child);
	  CATCH_DFPN;
	  continue;
	}
	else if (0 == disproof)//不詰み
	{
	  ntesuki_assert(proof >= ProofDisproof::PROOF_LIMIT);
	  result = (*record_child)[pass_left];
	  (*record)[pass_left] = result;
	  record->setBestMove(moves[i]);
	  ntesukiCheckmateReason.disproofByChildCache (key, pass_left, false);
	  RETURN;
	}

	ntesuki_assert(INITIAL_PROOF_LIMIT <= proof ^ disproof != 0);
	is_old = (record_child->distance <= record->distance);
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
	best_move = moves[i];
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
      result = ProofDisproof::Checkmate();
      (*record)[pass_left] = result;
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
      (*record)[pass_left] = result;
      RETURN;
    }

    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proofLimit, proof_child) - sum_proof;
    ntesuki_assert(proofLimit > sum_proof);// disproof_child
    disproof_child = std::min(disproofLimit, disproof_child2 + 1);

    DefenseHelper<NtesukiSearcher, P> helper(this,
					     key.newHashWithMove(best_move),
					     proof_child,
					     disproof_child,
					     pass_left,
					     distance + 1,
					     keys);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);
    CATCH_DFPN;
    if (result.isCheckmateFail())
    {
      (*record)[pass_left] = result;
      ntesuki_assert(record->isVisited());
      record->setBestMove(best_move);
      ntesukiCheckmateReason.disproofByDoUndo (key, pass_left, false);
      RETURN;
    }
  }
}

template <Player P>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const HashKey key = HashKey::calcHash(state);
#ifndef NDEBUG
  PdNtesukiRecord* record =
    table.allocate(key, Position::STAND(), 0);//the root node
#endif
  result = ProofDisproof::Bottom();

  for (passLimit = 0;
       !result.isCheckmateSuccess()
	 && passLimit < maxPass;
       ++passLimit)
  {
    if (verbose) std::cerr << "passlimit\t" << passLimit << "...";
    ntesuki_assert(!record->isVisited());
    if (P == state.getTurn())
    {
      attack<P>(key, INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		passLimit, 0, KeyVector());
    }
    else//P != state.getTurn()
    {
      defense<PlayerTraits<P>::opponent >(key, INITIAL_PROOF_LIMIT,
					  INITIAL_DISPROOF_LIMIT,
					  passLimit, Position::STAND(), 0,
					  KeyVector());
    }
    ntesuki_assert(table.isConsistent(key, state));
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
