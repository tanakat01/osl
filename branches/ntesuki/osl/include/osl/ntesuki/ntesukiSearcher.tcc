/* ntesukiSearcher.tcc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/attackBackOraclePool.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"

using namespace osl;
using namespace osl::ntesuki;

//#define NO_AB_SIMULATION
//#define NO_SIMULATION
//#define NO_DISPROOF_SIMULATION
//#define NO_ATTACK_BACK_BUT_SIMULATION
//#define LESS_NTESUKI_FIRST


#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  if(!table.isConsistent<attacker>(record, state))\
  { std::cerr << "table corrupt\n"; abort();};\
  if (record->getValue<attacker>(pass_left).proof() == 0)\
    assert(record->getValue<attacker>(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValue<attacker>(pass_left).disproof() == 0)\
    assert(record->getValue<attacker>(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
  assert(result.isFinal() == record->getValue<attacker>(pass_left).isFinal());\
  CATCH_DFPN; \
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
  PdNtesukiRecord* record;
  int distance;
  int non_checkmove_count;
public:
  AttackHelper(Search* searcher,
	       PdNtesukiRecord* record,
	       unsigned int proof_limit,
	       unsigned int disproof_limit,
	       unsigned int pass_left,
	       int distance,
	       int non_checkmove_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left),
      searcher(searcher), record(record),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }
	
  void operator()(Position last_to)
  {
    (*searcher).template defense<PlayerTraits<P>::opponent>
      (record, proof_limit, disproof_limit, pass_left, last_to,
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

  int distance;
  int non_checkmove_count;
public:
  DefenseHelper(Search* searcher,
		PdNtesukiRecord* record,
		unsigned int proof_limit,
		unsigned int disproof_limit,
		unsigned int pass_left,
		int distance,
		int non_checkmove_count)
    : proof_limit(proof_limit), disproof_limit(disproof_limit),
      pass_left(pass_left), searcher(searcher), record(record),
      distance(distance), non_checkmove_count(non_checkmove_count)
  {
  }

  void operator()(Position p)
  {
    (*searcher).template attack<PlayerTraits<P>::opponent>
      (record, proof_limit, disproof_limit, pass_left, distance, non_checkmove_count);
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


/* ===================
 * Attack
 */
template <Player P>
void osl::ntesuki::NtesukiSearcher::
attack(PdNtesukiRecord* record,
       unsigned int proof_limit, unsigned int disproof_limit,
       const int pass_left, unsigned short distance,
       int non_checkmove_count)
{
  const Player attacker = P;
#ifndef NDEBUG
  const Player defender = PlayerTraits<P>::opponent;
  assert(!EffectUtil::isKingInCheck(defender, state));
#endif
  assert(P == state.getTurn());
  assert(proof_limit < ProofDisproof::PROOF_LIMIT);
  assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  ++node_count;
  RETURN_ON_STOP;

  assert (!record->getValue<attacker>(pass_left).isFinal());
  if (record->getValue<attacker>(pass_left).isFinal())
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }
  assert(record->getBestMove<attacker>(pass_left) == NULL);
  assert(table.isConsistent<attacker>(record, state));
  
  PdNtesukiRecord::VisitLock visitLock(record);
  record->distance = distance < record->distance ? distance : record->distance;

  assert(record->getValue<attacker>(pass_left).proof() != 0);
  assert(record->getValue<attacker>(pass_left).disproof() != 0);
  assert(record->getValue<attacker>(pass_left).proof() < proof_limit);
  assert(record->getValue<attacker>(pass_left).disproof() < disproof_limit);

  /* ·ë²Ì¤ò Hash ¤Ë³ÊÇ¼
   */
  assert(proof_limit > 0);
  assert(disproof_limit > 0);
  result = ProofDisproof(proof_limit, disproof_limit);
  TRY_DFPN;
  record->setResult<attacker>(pass_left, result, NULL, NULL, false);
  CATCH_DFPN;

  /*
   * ¹¶¤á¼ê¤ÎÀ¸À®
   * - Í¿¤¨¤é¤ì¤¿ Move Generator ¤Ç ¼êÀ¸À®
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, gam);
    CATCH_DFPN;
    if (record->getValue<attacker>(pass_left).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }
  NtesukiMoveList& moves = record->moves<attacker>();

  /* n ¤¬¾¯¤Ê¤¤¤È¤­¤Î·ë²Ì¤ò»²¾È
   */
  if (pass_left > 0)
  {
    result = record->getValue<attacker>(pass_left - 1);
    if (result.proof() < proof_limit &&
	result.disproof() < disproof_limit)
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;

      unsigned int node_count_orig = node_count;
      attack<P>(record, proof_limit, disproof_limit,
		pass_left - 1, distance, non_checkmove_count);

      unsigned int nodes_read = record->getNodesRead<attacker>(pass_left - 1)
	+ node_count - node_count_orig;
      record->setNodesRead<attacker>(pass_left - 1, nodes_read);

      CATCH_DFPN;
      RETURN_ON_STOP;
    }

    if (result.isCheckmateSuccess())
    {
      assert(record->getValue<attacker>(pass_left).isCheckmateSuccess());
      RETURN;
    }
    /* first determin values for less ntesuki
     */
    if (!result.isCheckmateFail() &&
#ifdef LESS_NTESUKI_FIRST
       true)
#else
        record->getNodesRead<attacker>(pass_left - 1) < 1000)
#endif 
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
  /* ¹¶¤á¼ê¤¬¤Ê¤¯¤Ê¤ë¢ª¼ºÇÔ */
  if (moves.empty())
  {
    result = ProofDisproof::NoCheckmate();
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);
    CATCH_DFPN;
    RETURN;
  }
  assert(!moves.empty());

  assert(record->getValue<attacker>(pass_left).proof() != 0);
  assert(record->getValue<attacker>(pass_left).disproof() != 0);
  /*
   * ¹¶¤á¤ë¼ê¤Î¼Â¹Ô
   */
  bool read_nopromote = false;
  for (;;)
  {
    assert(record->getValue<attacker>(pass_left).proof() != 0);
    assert(record->getValue<attacker>(pass_left).disproof() != 0);
    unsigned int sum_disproof = 0,	//for non-old children
      max_disproof = 0;	//for old children
    unsigned int proof_child = ProofDisproof::BigProofNumber,
      proof_child2   = ProofDisproof::BigProofNumber,
      disproof_child = ProofDisproof::BigProofNumber;
    NtesukiMove *best_move = NULL;

    assert(table.isConsistent<attacker>(record, state));

    bool all_old = true;
    bool has_move_to_expand = false;
    bool loop = false;
    bool pawn_checkmate = false;
    bool depthlimit_cut = false;
    unsigned short min_old_child_age = SHRT_MAX;

    /* select moves
     */
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isPawnDropCheckmate())
      {
	pawn_checkmate = true;
	continue;
      }
      if (move.isCheckmateFail<attacker>(pass_left)) continue;
      if (!move.isCheck() && 0 == pass_left) continue;
      if (!read_nopromote && move.isNoPromote()) continue;

      unsigned int proof = move.getProof(pass_left, pass_estimated_proof);
      unsigned int disproof = move.getDisproof(pass_left, pass_estimated_disproof);

      bool is_old = false;
      PdNtesukiRecord *record_child = table.findWithMove(record, move);
      if (record_child)
      {
	assert(move.getRecord());
	if (record_child->isVisited())
	{
	  /* ¥ë¡¼¥×È¯¸« */
	  //move.setCheckmateFail<attacker>(pass_left);
	  loop = true;
	  continue;
	}
	
	proof = record_child->getValue<attacker>(pass_left).proof();
	disproof = record_child->getValue<attacker>(pass_left).disproof();

	if (0 == disproof)//ÉÔµÍ¤ß
	{
	  assert(proof >= ProofDisproof::PROOF_LIMIT);
	  move.setCheckmateFail<attacker>(pass_left);

	  continue;
	}
	else if (0 == proof)//µÍ¤ß
	{
	  if (0 == pass_left &&
	      record_child->getValue<attacker>(pass_left).
	      isPawnDropFoul(move.getMove()))
	  {
	    move.setPawnDropCheckmate();
	    move.setCheckmateFail<attacker>(pass_left);
	    pawn_checkmate = true;
	    continue;
	  }
	  assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	  result = ProofDisproof::Checkmate();
	  move.setCheckmateSuccess<attacker>(pass_left);
	  TRY_DFPN;
	  record->setResult<attacker>(pass_left, result, &move, NULL, false);
	  CATCH_DFPN;
	  RETURN;
	}

	assert(INITIAL_DISPROOF_LIMIT <= disproof ^ proof != 0);
	is_old = (record_child->distance <= record->distance);
#if 0
	if (!move.isCheck() &&
	    !record_child->shouldRead<attacker>(pass_left, record))
	{
	  has_move_to_expand = true;
	  continue;
	}
#endif
      }

      /* Proof Disproof ¤ÎÄ´À°¤Ï¤³¤³¤Ç
       */
      /* ¤³¤³¤«¤é¤³¤Î¼ê¤Î Proof Disproof ¤òÍøÍÑ¤·¤Æ·×»»
       */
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
    }//selectChild

    if (best_move == NULL)
    {
#if 1
      if (pawn_checkmate)
      {
	if (!read_nopromote)
	{
	  read_nopromote = true;
	  continue;
	}
	result = ProofDisproof::PawnCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
#endif
      if (has_move_to_expand)
      {
	record->nextNtesukiReadLimit<attacker>(pass_left);
	result = ProofDisproof::NoCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      assert(proof_child == ProofDisproof::BigProofNumber);

      if (depthlimit_cut) /* ¤Á¤ã¤ó¤ÈÆÉ¤ó¤Ç¤¤¤Ê¤¤¥Î¡¼¥É¤¬¤¢¤ë */
      {
	result = ProofDisproof::AttackBack(); /* TODO ÀìÍÑ¤Î¾õÂÖ¤òºîÀ® */
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      if (loop) /* ¥ë¡¼¥×¤¬¤¢¤Ã¤¿ */
      {
	result = ProofDisproof::LoopDetection();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
      else /* Á´¤Æ¤Î¼ê¤¬ÉáÄÌ¤ËÈ¿¾Ú¤µ¤ì¤¿ */
      {
	result = ProofDisproof::NoCheckmate();
	TRY_DFPN;
	record->setResult<attacker>(pass_left, result, NULL, NULL, false);
	CATCH_DFPN;
	RETURN;
      }
    }

    assert(proof_child != 0);
    assert(sum_disproof < ProofDisproof::DISPROOF_LIMIT);

    /* we only have older children
     *  We might have to re-search
     */
    if (all_old)//(0 == sum_disproof)
    {
      sum_disproof = max_disproof;
      record->distance = min_old_child_age;
    }

    assert((sum_disproof != 0) &&
	   (proof_child < ProofDisproof::PROOF_LIMIT));

    result = ProofDisproof(proof_child, sum_disproof);
    record->setResult<attacker>(pass_left, result, NULL, NULL, false);

    /* Â¾¤òÆÉ¤à
     */
    if ((proof_limit <= proof_child) ||
	(disproof_limit <= sum_disproof))
    {
      assert(!result.isFinal());
      RETURN;
    }

    /* ¼ê¤ò»î¤¹
     */
    proof_child = std::min(proof_limit, proof_child2 + 1);
    assert(disproof_limit > sum_disproof);// disproof_child
    disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
				       disproof_limit, disproof_child) - sum_disproof;

    int non_checkmove_count_child = non_checkmove_count;
    if (!best_move->isCheck()) ++non_checkmove_count_child;

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, *best_move);
    result = record_child->getValue<attacker>(pass_left);

    if (!result.isFinal())
    {
      AttackHelper<NtesukiSearcher, P> helper(this,
					      record_child,
					      proof_child,
					      disproof_child,
					      pass_left,
					      distance + 1,
					      non_checkmove_count_child);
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
      //const bool is_attack_back = (result == ProofDisproof::AttackBack());
      best_move->setCheckmateFail<attacker>(pass_left);
#ifndef NO_DISPROOF_SIMULATION
      if (result == ProofDisproof::AttackBack())
      {
	const PdNtesukiRecord* record_best = best_move->getRecord();
	for (NtesukiMoveList::iterator move_it = moves.begin();
	     move_it != moves.end(); ++move_it)
	{
	  NtesukiMove& move = *move_it;
	  if ((0 == pass_left) && !move.isCheck())
	    continue;
	  if (move.isCheck() != best_move->isCheck())
	    continue;

	  PdNtesukiRecord *record_child = table.allocateWithMove(record,
								 distance + 1,
								 move);

	  if (record_child->getValue<attacker>(pass_left).isFinal())
	    continue;

	  if (record_child->isVisited())
	    continue;

	  bool simulation_result;
	  CallSimulationAttack<NtesukiSimulationSearcher, P> helper(simulator,
								    record_child,
								    record_best,
								    pass_left,
								    distance + 1,
								    simulation_result);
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
      }
#endif
    }
    assert(table.isConsistent<attacker>(record, state));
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
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  assert (pass_left > 0);

  NtesukiMoveList::iterator pass_it =
    std::find(record->moves<attacker>().begin(),
	      record->moves<attacker>().end(),
	      Move::PASS(defender));
  assert(pass_it != record->moves<attacker>().end());
  NtesukiMove& pass = *pass_it;
  PdNtesukiRecord* record_pass = table.allocateWithMove(record,
							distance + 1,
							pass);
  result = record_pass->getValue<attacker>(pass_left - 1);

  if (record_pass->isVisited())
  {
    ++blockByPass;
    result = ProofDisproof::LoopDetection();
    pass.setCheckmateFail<attacker>(pass_left);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, &pass, NULL, false);
    CATCH_DFPN;
    return false;
  }

  if (0 == result.proof())//µÍ¤ß
  {
    pass.setCheckmateSuccess<attacker>(pass_left);
    record->setNtesuki<attacker>(pass_left);
    return true;
  }
  else if (0 == result.disproof())//ÉÔµÍ¤ß
  {
    assert(result.proof() >= ProofDisproof::PROOF_LIMIT);
    pass.setCheckmateFail<attacker>(pass_left);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, &pass, NULL, false);
    CATCH_DFPN;
    return false;
  }

  if (result.proof() >= proof_limit ||
      result.disproof() >= disproof_limit)//´û¤Ë½½Ê¬ÆÉ¤ó¤Ç¤¤¤ë
  {
    return false;
  }

  DefenseHelper<NtesukiSearcher, defender> helper(this,
						  record_pass,
						  proof_limit,
						  disproof_limit,
						  pass_left - 1,
						  distance + 1,
						  0);
  TRY_DFPN;
  ApplyMoveWithPath<defender>::doUndoMoveOrPass(state, path, pass.getMove(),
						helper);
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
    pass.setCheckmateFail<attacker>(pass_left);
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, &pass, NULL, false);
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
void osl::ntesuki::NtesukiSearcher::
defense(PdNtesukiRecord* record,
	unsigned int proof_limit, unsigned int disproof_limit,
	int pass_left, Position last_to, unsigned short distance,
	int non_checkmove_count)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;

  assert(P == state.getTurn());
  assert(proof_limit    < ProofDisproof::PROOF_LIMIT);
  assert(disproof_limit < ProofDisproof::DISPROOF_LIMIT);

  const bool under_attack = EffectUtil::isKingInCheck(P, state);
  assert(under_attack || (pass_left > 0));
  assert(!EffectUtil::isKingInCheck(attacker, state));

  ++node_count;
  RETURN_ON_STOP;
  if (node_count > read_node_limit || *stop_flag)
  {
    return;
  }

  assert (!record->getValue<attacker>(pass_left).isFinal());
  if (record->getValue<attacker>(pass_left).isFinal())
  {
    result = record->getValue<attacker>(pass_left);
    RETURN;
  }
  assert(record->getBestMove<attacker>(pass_left) == NULL);
  assert(table.isConsistent<attacker>(record, state));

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

  /* n ¤¬¾¯¤Ê¤¤¤È¤­¤Î·ë²Ì¤ò»²¾È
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

      unsigned int node_count_orig = node_count;
      defense<P>(record, proof_limit, disproof_limit,
		 pass_left - 1, last_to, distance, non_checkmove_count);

      unsigned int nodes_read = record->getNodesRead<attacker>(pass_left - 1)
	+ node_count - node_count_orig;
      record->setNodesRead<attacker>(pass_left - 1, nodes_read);

      CATCH_DFPN;
      RETURN_ON_STOP;
    }

    if (result.isCheckmateSuccess())
    {
      assert(record->getValue<attacker>(pass_left).isCheckmateSuccess());
      RETURN;
    }

    /* first determin values for less ntesuki
     */
    if (!result.isCheckmateFail() &&
#ifdef LESS_NTESUKI_FIRST
      true)
#else
	record->getNodesRead<attacker>(pass_left - 1) < 1000)
#endif 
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

  /* ÄÌ¾ï¤Î¼êÀ¸À®
   */
  if (record->needMoveGeneration<attacker>())
  {
    record->setUpDefenseNode<P>(state, gdm, last_to);
    if (record->getValue<attacker>(pass_left).isCheckmateFail())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::NoCheckmate();
      RETURN;
    }

    if (record->moves<attacker>().empty())
    {
      result = ProofDisproof::NoEscape();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }

  }
  NtesukiMoveList& moves = record->moves<attacker>();
  assert(!moves.empty());
  assert(!record->getValue<attacker>(pass_left).isFinal());

  //PASS
  if (!record->isNtesuki<attacker>(pass_left) &&
      !under_attack)
  {
    if (!verifyNtesuki<attacker>(record, distance,
				 proof_limit,
				 disproof_limit,
				 pass_left))
    {
      RETURN;
    }

    if (record->getValue<attacker>(pass_left).isFinal())
    {
      result = record->getValue<attacker>(pass_left);
      RETURN;
    }

    //the first time we succeeded a pass
#ifndef NO_SIMULATION
    NtesukiMoveList::iterator pass_it =
      std::find(record->moves<attacker>().begin(),
		record->moves<attacker>().end(),
		Move::PASS(defender));
    assert(pass_it != record->moves<attacker>().end());
    const PdNtesukiRecord* record_best = pass_it->getRecord();
    for (NtesukiMoveList::iterator move_it = moves.begin();
	 move_it != moves.end(); ++move_it)
    {
      NtesukiMove& move = *move_it;
      if (move.isAttackBack())
      {
	continue;
      }
      
      PdNtesukiRecord *record_child = table.allocateWithMove(record,
							     distance + 1,
							     move);
      
      if(record_child->getValue<attacker>(pass_left).isFinal())
      {
	if (record_child->getValue<attacker>(pass_left).isCheckmateFail())
	{//we have found the best move!
	  break;
	}
	continue;
      }
      assert(record_child->getBestMove<attacker>(pass_left) == NULL);

      bool simulation_result;
      CallSimulationDefense<NtesukiSimulationSearcher, P> helper(simulator,
								 record_child,
								 record_best,
								 pass_left,
								 distance + 1,
								 simulation_result);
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
#endif
  }
  /* ¼õ¤±¤ë¼ê¤Î¼Â¹Ô
   */
  for (;;)
  {
    /* min_disproof, sum_proof, selectChild ¤ò¼Â¹Ô
     */
    unsigned int sum_proof = 0,	//for non-old children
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
      assert(!move.isCheckmateFail<attacker>(pass_left));

      unsigned int proof = move.getProof(pass_left, pass_estimated_proof);
      unsigned int disproof = move.getDisproof(pass_left, pass_estimated_disproof);

      bool is_old = false;
      PdNtesukiRecord *record_child = NULL;

      /* ÄÌ¾ï¤Î¼ê¤òÄ´¤Ù¤ë */
      if (move.isNormal())
      {
	record_child = table.findWithMove(record, move);
	if (record_child)
	{
	  if (record_child->isVisited())
	  {
	    /* ¥ë¡¼¥×È¯¸« */
	    result = ProofDisproof::LoopDetection();
	    move.setCheckmateFail<attacker>(pass_left);
	    TRY_DFPN;
	    record->setResult<attacker>(pass_left, result, &move, NULL, false);
	    CATCH_DFPN;
	    RETURN;
	  }

	  proof    = record_child->getValue<attacker>(pass_left).proof();
	  disproof = record_child->getValue<attacker>(pass_left).disproof();
	  if (0 == proof)//µÍ¤ß
	  {
	    assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
	    move.setCheckmateSuccess<attacker>(pass_left);
	    continue;
	  }
	  else if (0 == disproof)//ÉÔµÍ¤ß
	  {
	    assert(proof >= ProofDisproof::PROOF_LIMIT);
	    result = record_child->getValue<attacker>(pass_left);
	    move.setCheckmateFail<attacker>(pass_left);
	    TRY_DFPN;
	    record->setResult<attacker>(pass_left, result, &move, NULL, false);
	    CATCH_DFPN;
	    RETURN;
	  }
	  assert(INITIAL_PROOF_LIMIT <= proof ^ disproof != 0);
	  is_old = (record_child->distance <= record->distance);
	}//has record
      }//normal move

      /* ¥Ñ¥¹¤òÄ´¤Ù¤ë */
      else if (move.isPass())
      {
	continue;
      }//pass

      /* È¿·â¤Î¼ê¤òÄ´¤Ù¤ë */
      else if (move.isAttackBack())
      {
	if (pass_left == 0) continue;
	//things here should change
	record_child = record;

	proof    = record_child->getValue<defender>(pass_left - 1).disproof();
	disproof = record_child->getValue<defender>(pass_left - 1).proof();

	if (0 == proof)//µÍ¤ß
	{
	  move.setCheckmateSuccess<attacker>(pass_left);
	  continue;
	}
	else if (0 == disproof)//ÉÔµÍ¤ß
	{
	  ++blockByAttackBack;
	  assert(proof >= ProofDisproof::PROOF_LIMIT);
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
      assert(disproof != 0);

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

    /* Áª¤ó¤À¼ê¤ò¶ãÌ£¤¹¤ë
     */
    if (NULL == best_move)
    {
      result = ProofDisproof::Checkmate();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
    assert(disproof_child != 0);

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
    assert(proof_limit > sum_proof);// disproof_child
    disproof_child = std::min(disproof_limit, disproof_child2 + 1);

    /* ¼ê¤ò»î¤¹
     */

    /* ÄÌ¾ï¤Î¼ê¤ò»î¤¹ */
    if (best_move->isNormal())
    {
      PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, *best_move);
      result = record_child->getValue<attacker>(pass_left);
      if (!result.isFinal())
      {
	DefenseHelper<NtesukiSearcher, P> helper(this,
						 record_child,
						 proof_child,
						 disproof_child,
						 pass_left,
						 distance + 1,
						 non_checkmove_count);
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
    }

    /* È¿·â¤ò»î¤¹ */
    else if (best_move->isAttackBack())
    {
      assert(pass_left > 0);
      result = ProofDisproof();

#ifndef NO_AB_SIMULATION
      /* È¿·â¤Î¥·¥ß¥å¥ì¡¼¥·¥ç¥ó
       */
      while (!result.isFinal())
      {
	const PdNtesukiRecord *record_orig = 
	  attackBackOraclePool.getSuccess(pass_left - 1, record->age);
	if (!record_orig) break;
	TRY_DFPN;
	bool simulation_result = simulator.template
	  startFromAttackProof<defender>(record, record_orig,
					 pass_left - 1, distance);
	result = record->getValue<defender>(pass_left - 1);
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
#if 0//¾ÚÌÀ¶ð¤¬Æþ¤ë¤Þ¤Ç¤Ï¡¤²áÅÙ¤Ê simulation ¤Ï¶Ø»ß
      //#ifndef NO_DISPROOF_SIMULATION
      while (!result.isFinal())
      {
	const PdNtesukiRecord *record_orig = 
	  attackBackOraclePool.getFail(pass_left - 1, record->age);
	if (!record_orig) break;
	TRY_DFPN;
	bool simulation_result = simulator.template
	  startFromAttackDisproof<defender>(record, record_orig,
					    pass_left - 1, distance);
	result = record->getValue<defender>(pass_left - 1);
	if (simulation_result)
	{
	  result = ProofDisproof::Checkmate();
	  break;
	}
	CATCH_DFPN;
      }
#endif
#endif
      if (!result.isFinal())
      {
	TRY_DFPN;
	// notice that the proof and disproof number is swapped here
	PdNtesukiRecord::UnVisitLock unVisitLock(record);
	attack<P>(record, disproof_child, proof_child,
		  pass_left - 1, distance, 0);
	CATCH_DFPN;
	RETURN_ON_STOP;

#if 0//¾ÚÌÀ¶ð¤¬Æþ¤ë¤Þ¤Ç¤Ï¡¤²áÅÙ¤Ê simulation ¤Ï¶Ø»ß
	//#ifndef NO_AB_SIMULATION
	if (result.isCheckmateSuccess())
	{
	  std::cerr << "ADDING: " << record->key.getPieceStand()
		    << "\n";
	  attackBackOraclePool.addSuccess(pass_left -  1, record);
	}
#endif
      }
      if (result.isCheckmateSuccess())
      {
	//attack back success
	++blockByAttackBack;
	assert(record->getValue<attacker>(pass_left) == ProofDisproof::AttackBack());
	assert(record->getBestMove<attacker>(pass_left) &&
	       record->getBestMove<attacker>(pass_left)->isAttackBack());
	result = ProofDisproof::AttackBack();
	/* we have to return here, as values are all set around here
	 */
	RETURN;
      }
      else
      {
	// swap the proof and disproof back
	unsigned int proof_ab = result.proof();
	unsigned int disproof_ab = result.disproof();
	result = ProofDisproof(disproof_ab, proof_ab);
      }
    }
    else
    {
      //move is not normal, pass, or attackback
      assert(false);
    }

    /* ·ë²Ì¤ò¶ãÌ£¤¹¤ë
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
    assert(table.isConsistent<attacker>(record, state));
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
	attack<defender>(record, 1000, 1000,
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

    assert(state.getTurn() == attacker);
    defense<attacker>(record, 1000, 1000,
		      pass_left,
		      Position::STAND(), 0, 0);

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
  assert(state.getTurn() == P);
}

template <Player P>
int  osl::ntesuki::NtesukiSearcher::
search()
{
  const Player attacker = P;
  const Player defender = PlayerTraits<P>::opponent;
  const HashKey key = HashKey::calcHash(state);  

  PdNtesukiRecord *record = table.allocate(key, 0);

  for (passLimit = 0;
       !result.isCheckmateSuccess()
	 && passLimit < maxPass;
       ++passLimit)
  {

    populateAttackBackOraclePool<P>(passLimit - 1);
    //tryTwoMove<P>(passLimit - 1);

    if (verbose)
    {
      std::cerr << "pass_estimated_proof "
		<< pass_estimated_proof << "\n";
      std::cerr << "pass_estimated_disproof "
		<< pass_estimated_disproof << "\n";
      std::cerr << "attack_back_estimated_proof "
		<< attack_back_estimated_proof << "\n";
      std::cerr << "attack_back_estimated_disproof "
		<< attack_back_estimated_disproof << "\n";
    }

    if (verbose) std::cerr << "passlimit\t" << passLimit << "...";
    result = ProofDisproof();
    if (attacker == state.getTurn())
    {
      //attack<attacker>(record, INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
      static const int GRAIN = 100;
      unsigned int proof_limit = GRAIN, disproof_limit = GRAIN;
      while (!result.isFinal())
      {
	attack<attacker>(record, proof_limit, disproof_limit,
			 passLimit, 0, 0);
	if (node_count > read_node_limit || *stop_flag)
	{
	  if (verbose) std::cerr << "Limit Reached" << std::endl;
	  return NtesukiNotFound;
	}
	proof_limit = GRAIN + result.proof() - result.proof() % GRAIN;
	disproof_limit = GRAIN + result.disproof() - result.disproof() % GRAIN;
	//if (verbose) std::cerr << proof_limit << "\t" << disproof_limit << "\n";
      }
    }
    else//P != attacker
    {
      if (0 == passLimit)
      {
	if (!EffectUtil::isKingInCheck(P, state))
	{
	  if (verbose) std::cerr << "No Check" << std::endl;
	  continue;
	}
      }
      defense<defender>(record, INITIAL_PROOF_LIMIT,
			INITIAL_DISPROOF_LIMIT,
			passLimit,
			Position::STAND(),
			0, 0);
	if (node_count > read_node_limit || *stop_flag)
	{
	  if (verbose) std::cerr << "Limit Reached" << std::endl;
	  return NtesukiNotFound;
	}
    }
    assert(table.isConsistent<attacker>(record, state));
    if (verbose) std::cerr << result << std::endl;
    if (result.isCheckmateSuccess()) return passLimit;

    assert(result.isCheckmateFail());
    pass_estimated_proof = 10;
    pass_estimated_disproof = 10;

  }//for
  assert(passLimit == maxPass);

  return NtesukiNotFound;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
