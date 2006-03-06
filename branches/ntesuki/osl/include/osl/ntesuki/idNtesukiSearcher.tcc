/* idNtesukiSearcher.tcc
 */
#include "osl/ntesuki/idNtesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"
#include "enhancements.h"

using namespace osl;
using namespace osl::ntesuki;


#define RETURN return

#define RETURN_ON_STOP \
  if (node_count > read_node_limit || *stop_flag)\
  {\
    return;\
  }


/* ===================
 * misc
 */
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
osl::ntesuki::IdNtesukiSearcher::
AttackHelper
{
  unsigned int depth, depth_left, pass_left;
  Search* searcher;
  PdNtesukiRecord* record;
  int distance;
public:
  AttackHelper(Search* searcher,
	       PdNtesukiRecord* record,
	       unsigned int depth,
	       unsigned int depth_left,
	       unsigned int pass_left,
	       int distance)
    : depth(depth), depth_left(depth_left), pass_left(pass_left),
      searcher(searcher), record(record),
      distance(distance)
  {
  }
	
  void operator()(Position last_to)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (record, depth, depth_left, pass_left,
       distance);
  }
}; // AttackHelper

/* ===================
 *  Call Simulation Attack
 */
template <class Search,Player P>
class 
osl::ntesuki::IdNtesukiSearcher::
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
osl::ntesuki::IdNtesukiSearcher::
DefenseHelper
{
  unsigned int depth, depth_left, pass_left;
  Search* searcher;
  PdNtesukiRecord* record;

  int distance;
public:
  DefenseHelper(Search* searcher,
		PdNtesukiRecord* record,
		unsigned int depth,
		unsigned int depth_left,
		unsigned int pass_left,
		int distance)
    : depth(depth), depth_left(depth_left),
      pass_left(pass_left), searcher(searcher), record(record),
      distance(distance)
  {
  }

  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (record, depth, depth_left, pass_left, distance);
  }
};// DefenseHelper

/* ===================
 *  Call Simulation Defense
 */
template <class Search,Player P>
class 
osl::ntesuki::IdNtesukiSearcher::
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

/* ===================
 * Attack
 */
template <Player P>
void osl::ntesuki::IdNtesukiSearcher::
attack(PdNtesukiRecord* record,
       unsigned int depth, unsigned int depth_left,
       const int pass_left, unsigned short distance)
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(!EffectUtil::isKingInCheck(defender, state));

  ++node_count;
  RETURN_ON_STOP;

  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(table.isConsistent<attacker>(record, state));
  
  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ? distance : record->distance;

  ntesuki_assert(record->getValue<attacker>(pass_left).proof() != 0);
  ntesuki_assert(record->getValue<attacker>(pass_left).disproof() != 0);

  result = record->getValue<attacker>(pass_left);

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

  /* n が少ないときの結果を参照
   */
  if (pass_left > 0)
  {
    result = record->getValue<attacker>(pass_left - 1);
    if (result.proof() < depth_left)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      
      attack<P>(record, depth, depth_left,
		pass_left - 1, distance);
      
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

  bool unknown = false;

  /* 手を選ぶ
   */
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    NtesukiMove& move = *move_it;

    if (move.isCheckmateFail<attacker>(pass_left)) continue;
    if (!move.isCheck() && 0 == pass_left) continue;

    unsigned int proof = 1;
    PdNtesukiRecord *record_child = table.findWithMove(record, move);

    if (record_child)
    {
      if (record_child->isVisited())
      {
	/* ループ発見 */
	continue;
      }
	
      if (record_child->getValue<attacker>(pass_left).isCheckmateFail())
      {
	continue;
      }
      if (record_child->getValue<attacker>(pass_left)
	  == ProofDisproof::Checkmate())
      {
	if (record_child->getValue<attacker>(pass_left).
	    isPawnDropFoul(move.getMove()))
	{
	  continue;
	}
	result = ProofDisproof::Checkmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, &move, NULL, false);
	CATCH_DFPN;
	RETURN;
      }

      proof = record_child->getValue<attacker>(pass_left).proof();
    }

    if (proof < depth_left)
    {
      //try move
      PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, move);
      result = record_child->getValue<attacker>(pass_left);

      if (!result.isFinal())
      {
	AttackHelper<IdNtesukiSearcher, P> helper(this,
						  record_child,
						  depth + 1,
						  depth_left - 1,
						  pass_left,
						  distance + 1);
	PlayMoveLock pml(moves_played, move.getMove());
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;
	RETURN_ON_STOP;

	if (record->getValue<attacker>(pass_left).isFinal())
	{
	  result = record->getValue<attacker>(pass_left);
	  RETURN;
	}
      }

      if (result.isCheckmateSuccess())
      {
	result = ProofDisproof::Checkmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, &move, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      else if (result.isCheckmateFail())
      {
	//nothing
      }
      else
      {
	unknown = true;
      }
    }
    else//move not considered
    {
      unknown = true;
    }
  }

  if (unknown)
  {
    result = ProofDisproof::ProofDisproof(depth_left, 100);
  }
  else /* 全ての手が普通に反証された */
  {
    result = ProofDisproof::NoCheckmate();
  }

  TRY_DFPN;
  record->setResult<attacker>(pass_left, result, NULL, NULL, false,
			      NULL, &state);
  CATCH_DFPN;
}

template <Player P>
bool osl::ntesuki::IdNtesukiSearcher::
verifyNtesuki(PdNtesukiRecord* record,
	      unsigned short distance,
	      unsigned int depth,
	      unsigned int depth_left,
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

  if (result.proof() >= depth_left)//既に十分読んでいる
  {
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    return false;
  }

  ntesuki_assert(!result.isFinal());
  DefenseHelper<IdNtesukiSearcher, P> helper(this, record_pass, depth, depth_left,
					     pass_left - 1, distance + 1);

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

/* ===================
 * defense
 */
template <Player P>
void osl::ntesuki::IdNtesukiSearcher::
defense(PdNtesukiRecord* record,
	unsigned int depth, unsigned int depth_left,
	const int pass_left, unsigned short distance)
{
  const Player attacker = PlayerTraits<P>::opponent;
  
  ntesuki_assert(P == state.getTurn());

  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  
  ntesuki_assert(under_attack || (pass_left > 0));
  ntesuki_assert(!EffectUtil::isKingInCheck(attacker, state));

  ++node_count;
  RETURN_ON_STOP;

  ntesuki_assert(record);
  ntesuki_assert(!record->getValue<attacker>(pass_left).isFinal());
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);

  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ?
    distance : record->distance;

  result = record->getValue<attacker>(pass_left);
  /* n が少ないときの結果を参照
   * - when n equals 0, this node is disproven unless is under attack
   */
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    result = record->getValue<attacker>(pass_left - 1);

    if (result.proof() < depth_left)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;

      defense<P>(record, depth, depth_left,
		 pass_left - 1, distance);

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
    TRY_DFPN;
    if (!verifyNtesuki<P>(record, distance,
			  depth,
			  depth_left,
			  pass_left))
    {
      RETURN;
    }
    CATCH_DFPN;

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

  /* 手を選ぶ
   */
  bool unknown = false;
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); ++move_it)
  {
    NtesukiMove& move = *move_it;
    if (move.isCheckmateSuccess<attacker>(pass_left)) continue;
    ntesuki_assert(!move.isCheckmateFail<attacker>(pass_left));

#ifdef DELAY_CHECK_DEFENSE
    if (move.isCheck() &&
	pass_left > 0 &&
	!under_attack)
    {
      continue;
    }
#endif

    unsigned int proof = 1;

    PdNtesukiRecord *record_child = table.findWithMove(record, move);

    if (record_child)
    {
      if (record_child->isVisited())
      {
	/* ループ発見 */
	result = ProofDisproof::LoopDetection();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, &move, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
	
      record_child->getValue<attacker>(pass_left);
      if (record_child->getValue<attacker>(pass_left)
	  == ProofDisproof::Checkmate())//詰み
      {
	continue;
      }
      else if (record_child->getValue<attacker>(pass_left).isCheckmateFail())//不詰み
      {
	result = record_child->getValue<attacker>(pass_left);
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, &move, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      proof    = record_child->getValue<attacker>(pass_left).proof();
    }

    if (proof < depth_left)
    {
      PdNtesukiRecord *record_child =
	table.allocateWithMove(record, distance + 1, move);
      result = record_child->getValue<attacker>(pass_left);
      if (!result.isFinal())
      {
	DefenseHelper<IdNtesukiSearcher, P> helper(this,
						   record_child,
						   depth + 1,
						   depth_left - 1,
						   pass_left,
						   distance + 1);

	PlayMoveLock pml(moves_played, move.getMove());
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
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
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, &move, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      else if (result.isCheckmateSuccess())
      {
	//do nothing
      }
      else
      {
	unknown = true;
      }
      
    }
    else//move not considered
    {
      unknown = true;
    }

  }

  if (unknown)
  {
    result = ProofDisproof::ProofDisproof(depth_left, 100);
  }
  else /* 全ての手が普通に反証された */
  {
    result = ProofDisproof::NoCheckmate();
  }
  RETURN;
}

template <Player P>
int  osl::ntesuki::IdNtesukiSearcher::
search()
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  PdNtesukiRecord *record = table.allocate(key, PieceStand(WHITE, state), 0);
  passLimit = maxPass - 1;
  result = record->getValue<attacker>(passLimit);

  for (int depth_left = 1;; depth_left += 2)
  {
    if (verbose) std::cerr << "depth " << depth_left << "\t";

    if (attacker == state.getTurn())
    {
      attack<attacker>(record, 0, depth_left, passLimit, 0);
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
	defense<attacker>(record, 0, depth_left, passLimit, 0);
      }
    }

    if (node_count > read_node_limit || *stop_flag)
    {
      if (verbose) std::cerr << "Limit Reached" << std::endl;
      return ReadLimitReached;
    }
    if (verbose) std::cerr << result << std::endl;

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
    else
    {
      if (result.isCheckmateFail())
      {
	return NtesukiNotFound;
      }
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
