/* dfpnNtesuki.h
 */
#include "osl/ntesuki/dfpnNtesuki.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"

using namespace osl;
using namespace osl::ntesuki;

//#define NO_SIMULATION

#ifdef NDEBUG
#define RETURN \
  TRY_DFPN;\
  if ((*record)[passLeft].isFinal())\
    ntesukiCheckmateReason.isInSimulation(key);\
  CATCH_DFPN; \
  return
#define IS_RECORDED \
  TRY_DFPN;\
  ntesukiCheckmateReason.isInSimulation(key);\
  CATCH_DFPN;
#else
#define RETURN return
#define IS_RECORDED
#endif


//misc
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
template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <class Search,Player P>
class 
osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
AttackHelper
{
  unsigned int proofLimit, disproofLimit, passLeft;
  Search* searcher;
  int distance;
  KeyVector& keys;
public:
  AttackHelper(Search* searcher,
	       unsigned int proofLimit,
	       unsigned int disproofLimit,
	       unsigned int passLeft,
	       int distance,
	       KeyVector& keys)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), distance(distance),
      keys(keys)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (proofLimit, disproofLimit, passLeft, p, distance, keys);
  }
}; // AttackHelper

/* ===================
 *  Defense helper
 */
template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <class Search,Player P>
class 
osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
DefenseHelper
{
  unsigned int proofLimit, disproofLimit, passLeft;
  Search* searcher;
  int distance;
  KeyVector& keys;
public:
  DefenseHelper(Search* searcher,
		unsigned int proofLimit,
		unsigned int disproofLimit,
		unsigned int passLeft,
		int distance,
		KeyVector& keys)
    : proofLimit(proofLimit), disproofLimit(disproofLimit),
      passLeft(passLeft), searcher(searcher), distance(distance),
      keys(keys)
  {
  }
	
  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (proofLimit, disproofLimit, passLeft, distance, keys);
  }
};// DefenseHelper


/* ===================
 *  Ntesuki Searcher
 */

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
DfpnNtesukiSearcher(State& state,
		    unsigned int table_limit,
		    bool verbose,
		    int maxPass)
  : state(state), node_count(0),
    maxPass(maxPass),  verbose(verbose),
    path(state.getTurn()), table(table_limit, verbose),
    checkmate_searcher(1000000),
    blockByAttackBack(0), blockByPass(0)
{
  checkmate_searcher.setVerbose(verbose);
}

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <Player P>
void osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
setUpAttackNode(PdNtesukiRecord *record, int passLeft)
{
  record->setPath(path);
  GetAttackMoves gam;
  if (0 == passLeft)
    gam.template generate<P>(static_cast<const NumEffectState&>(state),
			     record->moves_checkmate, Position::STAND(), 0);
  else
    gam.template generate<P>(static_cast<const NumEffectState&>(state),
			     record->moves_ntesuki, Position::STAND(), passLeft);
}

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <Player P>
void osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
attack(unsigned int proofLimit, unsigned int disproofLimit,
       const unsigned int passLeft, unsigned short distance,
       const KeyVector& keys_to_try)
{
  ++node_count;
  if (node_count > read_node_limit)
  {
    throw ReadNodeLimit();
  }

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(proofLimit < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert(disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  const HashKey key = state.getHash();
  PdNtesukiRecord *record =
    table.allocate(key, Position::STAND(), distance);
  ntesuki_assert(!record->isVisited());
#ifndef NO_SIMULATION
  if (!keys_to_try.empty())
  {
    NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>
      simulator(state, table, path, checkmate_searcher, ntesukiCheckmateReason, verbose);

    for (size_t i = 0; i < keys_to_try.size(); ++i)
    {
      bool result_simulation = false;

      result_simulation = simulator.template
	startFromAttackProof<P>(state.getHash(), keys_to_try[i],
				passLeft, distance);
      if (result_simulation)
      {
	result = ProofDisproof::Checkmate();
	ntesuki_assert((*record)[passLeft].isCheckmateSuccess());
	RETURN;
      }
    }
    node_count += simulator.nodeCount();
  }
#endif
  
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);
  ntesuki_assert (record->isVisited());
  record->distance = distance < record->distance ? distance : record->distance;

  if (((*record)[passLeft].proof() >= proofLimit)
      || ((*record)[passLeft].disproof() >= disproofLimit))
  {
    result = (*record)[passLeft];
    RETURN;
  }

  /* 結果を Hash に格納
   */
  ntesuki_assert (proofLimit > 0);
  ntesuki_assert (disproofLimit > 0);
  result = ProofDisproof(proofLimit, disproofLimit);
  (*record)[passLeft] = result;
	    
  //n が少ないときの結果を参照
  if (passLeft > 0)
  {
    if (proofLimit >= (*record)[passLeft - 1].proof() ||
	(disproofLimit >= (*record)[passLeft - 1].disproof()))
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      attack<P>(proofLimit, disproofLimit, passLeft - 1, distance,
		keys_to_try);
    }
	  
    if ((*record)[passLeft - 1].isCheckmateSuccess())
    {
      IS_RECORDED;
      result = (*record)[passLeft - 1];
      (*record)[passLeft] = result;
      RETURN;
    }
  }
  /*
   * 攻め手の生成
   * - 与えられた Move Generator で 手生成
   */
  if (record->needMoveGeneration(passLeft))
  {
    setUpAttackNode<P>(record, passLeft);
  }
  MoveVector& moves = (0 == passLeft) ?
    record->moves_checkmate : record->moves_ntesuki;

  /* 攻め手がなくなる→失敗 */
  if (moves.empty())
  {
    result = ProofDisproof::NoCheckmate();
    (*record)[passLeft] = result;
    RETURN;
  }

  ntesuki_assert (record->isVisited());

  ntesuki_assert(!moves.empty());
  /*
   * 攻める手の実行
   */
  for (;;)
  {
    ntesuki_assert (record->isVisited());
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
	else if(0 == passLeft &&
		(*record_child)[passLeft].isPawnDropFoul(moves[i]))
	{
	  continue;
	}

	proof = (*record_child)[passLeft].proof();
	disproof = (*record_child)[passLeft].disproof();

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
	  (*record)[passLeft] = result;
	  ntesukiCheckmateReason.proofByChildCache (key, passLeft, false);
	  record->setBestMove(moves[i]);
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
	(*record)[passLeft] = result;
	RETURN;
      }
      else /* 打ち歩詰めしかない */
      {
	result = ProofDisproof::NoCheckmate();
	(*record)[passLeft] = result;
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
      (*record)[passLeft] = result;
      RETURN;
    }

    proof_child = std::min(proofLimit, proof_child2 + 1);
    ntesuki_assert (disproofLimit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproofLimit, disproof_child) - sum_disproof;


    AttackHelper<DfpnNtesukiSearcher, P> helper(this,
						proof_child,
						disproof_child,
						passLeft,
						distance + 1,
						keys);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);
    CATCH_DFPN;

    if (0 == passLeft &&
	result.isPawnDropFoul(best_move))
    {
      result = ProofDisproof::PawnCheckmate();
    }
    else if (result.isCheckmateSuccess())
    {
      result = ProofDisproof::Checkmate();
      (*record)[passLeft] = result;
      record->setBestMove(best_move);
      ntesukiCheckmateReason.proofByDoUndo (key, passLeft, false);
      RETURN;
    }
    ntesuki_assert (record->isVisited());
  }
}

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <Player P>
void osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
setUpDefenseNode(PdNtesukiRecord *record, int passLeft, Position last_to)
{
  record->setPath(path);
  if (0 == passLeft)
  {
    GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),
				 record->moves_checkmate);
  }
  else
  {
    GetDefenseMoves gdm;
    gdm.template generate<P>(static_cast<const NumEffectState&>(state),
			     record->moves_ntesuki, last_to);
  }
}

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <Player P>
void osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
defense(unsigned int proofLimit, unsigned int disproofLimit,
	unsigned int passLeft, Position last_to, unsigned short distance,
	const KeyVector& keys_to_try)
{
  ++node_count;
  if (node_count > read_node_limit)
  {
    throw ReadNodeLimit();
  }
  
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert (proofLimit    < ProofDisproof::PROOF_LIMIT);
  ntesuki_assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);

  const HashKey key = state.getHash();
#if 0
  {
    PdNtesukiRecord* record_no_take_back =
      table.find(key, Position::STAND());
    if (record_no_take_back &&
	(*record_no_take_back)[passLeft].isCheckmateFail())
    {
      result =  (*record_no_take_back)[passLeft];
      RETURN;
    }
  }
#endif

  PdNtesukiRecord* record = table.allocate(key, last_to, distance);
  ntesuki_assert (!record->isVisited());

#ifndef NO_SIMULATION
  if (!keys_to_try.empty())
  {
    NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>
      simulator(state, table, path, checkmate_searcher, ntesukiCheckmateReason, verbose);

    for (size_t i = 0; i < keys_to_try.size(); ++i)
    {
      bool result_simulation = simulator.template
	startFromDefenseDisproof<P>(key, keys_to_try[i],
				    passLeft, distance);
      if (result_simulation)
      {
	result = ProofDisproof::NoCheckmate();
	ntesuki_assert((*record)[passLeft].isCheckmateFail());
	RETURN;
      }
    }
    node_count += simulator.nodeCount();
  }
#endif
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
  ntesuki_assert (record->isVisited());

  record->distance = distance < record->distance ? distance : record->distance;

  /* 攻撃側に王手がかかっていないか調べる
   */
  const Position attackKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalidAttack
    = state.hasEffectBy(P, attackKingPosition);

  if (invalidAttack)
  {
    result =  ProofDisproof::NoCheckmate();
    (*record)[passLeft] = result;
    RETURN;
  }

  if (((*record)[passLeft].proof() >= proofLimit)
      || ((*record)[passLeft].disproof() >= disproofLimit))
  {
    result = (*record)[passLeft];
    ntesuki_assert (record->isVisited());
    RETURN;
  }

  result = ProofDisproof(proofLimit, disproofLimit);
  (*record)[passLeft] = result;
	    
  //n が少ないときの結果を参照
  if (passLeft > 0)
  {
    if (proofLimit >= ((*record)[passLeft - 1].proof()) ||
	(disproofLimit >= (*record)[passLeft - 1].disproof()))
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      TRY_DFPN;
      defense<P>(proofLimit, disproofLimit, passLeft - 1, last_to, distance,
		 keys_to_try);
      CATCH_DFPN;
    }
	    
    if ((*record)[passLeft - 1].isCheckmateSuccess())
    {
      result = (*record)[passLeft - 1];
      (*record)[passLeft] = result;
      ntesuki_assert (record->isVisited());
      RETURN;
    }
  }

  /*
   * 守り側の手を生成する
   *  - 王手がかかっているか調べる(王手がかかっていた場合には逃げる手を生成する)
   *  - そうでないなら，通常の手生成を行う
   */
  MoveVector moves;
  HashKey key_pass = HashKey();
  

  const Position kingPosition 
    = state.template getKingPosition<P>();
  const bool underAttack
    = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);

  //王手のかかっている局面
  if (underAttack)
  {
    if (record->needMoveGeneration(0))
    {
      setUpDefenseNode<P>(record, 0, last_to);
    }
    moves = record->moves_checkmate;

    if (moves.empty())
    {
      result = ProofDisproof::NoEscape();
      (*record)[passLeft] = result;
      ntesuki_assert (record->isVisited());
      RETURN;
    }
  }
  //王手のかかっていない局面
  else// !underAttack
  {
    /* パスができるか確認
     * できないのなら、ここは必死 (n), n > 0 ではない
     * (できないのは Pass の直後のみ)
     */
    if (0 == passLeft)
    {
      result = ProofDisproof::NoCheckmate();
      (*record)[passLeft] = result;
      record->setBestMove(Move::PASS(P));
      ntesukiCheckmateReason.disproofByPass (key, passLeft, false);
      ntesuki_assert (record->isVisited());
      RETURN;
    }
    
    /* ここで、受け方が反撃の即詰がないか調べる
     */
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
	(*record)[passLeft] = result;
	ntesukiCheckmateReason.disproofByAttackBack (key, passLeft, false);
	RETURN;
      }
    }
    /* ここでパスをしてみる
     */
    {
      const Move pass = Move::PASS(P);
      key_pass = key.newHashWithMove(pass);
      
      PdNtesukiRecord *record_child =
	table.find(key_pass, Position::STAND());
      
      if (record_child &&
	  record_child->isVisited())
      {
	++blockByPass;
	result = ProofDisproof::LoopDetection();
	(*record)[passLeft] = result;
	ntesuki_assert (record->isVisited());
	record->setBestMove(pass);
	ntesukiCheckmateReason.disproofByLoop (key, passLeft, false);
	RETURN;
      }

      KeyVector empty_keys;
      DefenseHelper<DfpnNtesukiSearcher, P> helper(this,
						   proofLimit,
						   disproofLimit,
						   passLeft - 1,
						   distance + 1,
						   empty_keys);
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass, helper);

      if (!result.isCheckmateSuccess())
      {
	if (result.isCheckmateFail())
	  ++blockByPass;
	
	(*record)[passLeft] = result;
	ntesuki_assert (record->isVisited());
	record->setBestMove(pass);
	ntesukiCheckmateReason.disproofByPass (key, passLeft, false);
	RETURN;
      }
    }

    if (record->needMoveGeneration(1))
    {
      setUpDefenseNode<P>(record, 1, last_to);
    }
    moves = record->moves_ntesuki;

    if (moves.empty())
    {
      result = ProofDisproof::Checkmate();
      (*record)[passLeft] = result;
      ntesuki_assert (record->isVisited());
      RETURN;
    }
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
    if (key_pass != HashKey())
    {
      keys.push_back(key_pass);
    }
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
	  (*record)[passLeft] = result;
	  ntesuki_assert (record->isVisited());
	  keys.push_back(key_child);
	  record->setBestMove(moves[i]);
	  ntesukiCheckmateReason.disproofByLoop (key, passLeft, false);
	  RETURN;
	}

	proof    = (*record_child)[passLeft].proof();
	disproof = (*record_child)[passLeft].disproof();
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
	  result = (*record_child)[passLeft];
	  (*record)[passLeft] = result;
	  record->setBestMove(moves[i]);
	  ntesukiCheckmateReason.disproofByChildCache (key, passLeft, false);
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
      (*record)[passLeft] = result;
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
      (*record)[passLeft] = result;
      RETURN;
    }

    proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
				    proofLimit, proof_child) - sum_proof;
    ntesuki_assert (proofLimit > sum_proof);// disproof_child
    disproof_child = std::min(disproofLimit, disproof_child2 + 1);

    DefenseHelper<DfpnNtesukiSearcher, P> helper(this,
						 proof_child,
						 disproof_child,
						 passLeft,
						 distance + 1,
    						 keys);
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);
    if (result.isCheckmateFail())
    {
      (*record)[passLeft] = result;
      ntesuki_assert (record->isVisited());
      record->setBestMove(best_move);
      ntesukiCheckmateReason.disproofByDoUndo (key, passLeft, false);
      RETURN;
    }
  }
}

template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
template <Player P>
int  osl::ntesuki::DfpnNtesukiSearcher<State, GetAttackMoves, GetDefenseMoves>::
search()
{
#ifndef NDEBUG
  PdNtesukiRecord* record =
    table.allocate(state.getHash(), Position::STAND(), 0);//the root node
#endif
  result = ProofDisproof::Bottom();

  for (passLimit = 0;
       !result.isCheckmateSuccess()
	 && passLimit < maxPass;
       ++passLimit)
    {
    if (verbose) std::cerr << "passlimit\t" << passLimit << "...";
    ntesuki_assert (!record->isVisited());
    if (P == state.getTurn())
    {
      attack<P>(INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		passLimit, 0, KeyVector());
    }
    else//P != state.getTurn()
    {
      defense<PlayerTraits<P>::opponent >(ProofDisproof::PROOF_LIMIT / 4 - 1,
					  ProofDisproof::DISPROOF_LIMIT / 4 - 1,
					  passLimit, Position::STAND(), 0,
					  KeyVector());
    }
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
