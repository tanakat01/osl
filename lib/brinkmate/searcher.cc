#include "osl/brinkmate/searcher.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_classifier/check.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_order/captureEstimation.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/container/moveVector.h"
#include <iostream>
#include <string>

static const int report_do_undo = 2;
static const int max_threshold = 65536*16;

osl::brinkmate::
Searcher::Searcher(Player attack, int verbose)
  : table(attack), checkmator(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT*64),
    count(0), verbose(verbose)
{
}

osl::brinkmate::
Searcher::~Searcher()
{
}

bool osl::brinkmate::
Searcher::search(HashEffectState& state, int depth)
{
  int t = 100;
  int c = 200;
  int d = 0;
  int r = 100;
  BrinkmateResult last_result = UNKNOWN;
  while (true)
  {
    if (verbose)
      std::cerr << "threatmate threshold " << t 
		<< ", defense check  " << d
		<< ", count " << count << "\n";
    for (int i=1; i<=depth; i+=2)
    {
      if (verbose)
	std::cerr << "depth " << i << "\n";
      last_result = search(state, i, t, c, d, r);
      if (isAttackSuccess(last_result))
      {
	if (verbose)
	  std::cerr << "success! count " << count 
		    << ", result " << last_result << "\n";
	break;
      }
    }
    if (isAttackSuccess(last_result))
    {
      if (r > max_threshold)
	break;
      r*=2;
      d+=1;
    }
    else
    {
      if (t > max_threshold)
	break;
      t*=2;
      c*=2;
    }
  }
  return isAttackSuccess(last_result);
}

osl::brinkmate::BrinkmateResult osl::brinkmate::
Searcher::search(HashEffectState& state,
		 int depth, int tnode, int cnode,
		 int dcm, int rnode)
{
  this->state = &state;
  root_conf.depth = depth;
  root_conf.threatmate_node = tnode;
  root_conf.checkmate_node = cnode;
  root_conf.defense_checkmove_count = dcm;
  root_conf.defense_checkmate_node = rnode;

  // test root threatmate by defender
  const bool root_threatmate = isThreatmateState();
  if (verbose && root_threatmate)
    std::cerr << "root_threatmate\n";

  // attack
  const BrinkmateResult result = attack(0, 0);
  assert(isSearchResult(result));

  return result;
}

void osl::brinkmate::
Searcher::setUpAttack(int depth_left, BrinkmateRecord *record)
{
  const bool in_check = EffectUtil::isKingInCheck(state->getTurn(), *state);
  if (record->conf.threatmate_node < root_conf.threatmate_node)
  {
    record->conf.threatmate_node = root_conf.threatmate_node;
    record->result = WORST_ATTACK;
    
    MoveVector moves;
    LegalMoves::generate(*state, moves);
    for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
    {
      if (std::find(record->moves.begin(), record->moves.end(), *p) 
	  != record->moves.end())
	continue;
      
      using namespace osl::move_classifier;
      if (PlayerMoveAdaptor<Check>::isMember(*state, *p))
      {
	// check
	record->moves.push_back(*p);
	continue;
      }

      // threat
      move_stack.push(*state, *p);

      const ProofDisproof threatmate = testThreatmateState();
      if (threatmate.isCheckmateSuccess())
	record->moves.push_back(*p);
      else if (threatmate.isUnknown())
	record->result = NOT_BRINKMATE;

      move_stack.pop();
    }
    if (in_check)
      std::sort(record->moves.begin(), record->moves.end(), 
		move_order::CaptureEstimation(*state));

  }
  record->conf.depth = std::max(record->conf.depth, depth_left);
  record->conf.checkmate_node = std::max(record->conf.checkmate_node,
					 root_conf.checkmate_node);
  record->conf.defense_checkmove_count
    = std::max(record->conf.defense_checkmove_count,
	       root_conf.defense_checkmove_count);
  record->conf.defense_checkmate_node
    = std::max(record->conf.defense_checkmate_node,
	       root_conf.defense_checkmate_node);
}

bool osl::brinkmate::
Searcher::attack(BrinkmateRecord *record,
		 Move todo, int depth, int defense_check)
{
  if (verbose >= report_do_undo)
    std::cerr << std::string(depth,'+') << todo << "\n";

  record->is_visited = true;
  move_stack.push(*state, todo);
  const BrinkmateResult result = defense(depth+1, defense_check);
  move_stack.pop();
  record->is_visited = false;

  assert(isSearchResult(result));
  record->result = betterForAttack(record->result, result);

  if (isAttackSuccess(result))
  {
    if (verbose >= report_do_undo)
      std::cerr << "threat\n";
    record->best_move = todo;
    return true;
  }
  return false;
}

osl::brinkmate::BrinkmateResult osl::brinkmate::
Searcher::attack(int depth, int defense_check)
{
  ++count;
  assert(state->getTurn() == table.attacker);
  if (isWinningState(root_conf.checkmate_node))
  {
    BrinkmateRecord *record = table.allocate(state->getHash());
    record->result = CHECKMATE;
    record->conf.depth = max_threshold;
    record->conf.defense_checkmove_count = max_threshold;
    record->conf.defense_checkmate_node = max_threshold;
    return record->result;
  }
  const int depth_left = depthLeft(depth, defense_check);
  if (depth_left <= 0)
    return NOT_BRINKMATE;
  BrinkmateRecord *record = table.allocate(state->getHash());
  assert(record);
  if (record->is_visited)
    return LOOP_DETECTION;
  if (provedByRecord(depth_left, *record))
    return record->result;
  if (disprovedByRecord(depth_left, *record))
    return record->result;
  setUpAttack(depth_left, record);

  if (record->best_move.isNormal() 
      && attack(record, record->best_move, depth, defense_check))
    return record->result;
  for (BrinkmateRecord::vector_t::const_iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    if (attack(record, *p, depth, defense_check))
      return record->result;
  }
  
  return record->result;
}

void osl::brinkmate::
Searcher::setUpDefense(int depth_left, BrinkmateRecord *record)
{
  if (record->moves.empty())
  {
    MoveVector all_moves;
    for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
    {
      if (isEffectiveDefense(*p))
      {
	record->moves.push_back(*p);
      }
    }
    std::sort(record->moves.begin(), record->moves.end(), 
	      move_order::CaptureEstimation(*state));
  }
  record->conf.depth = std::max(record->conf.depth, depth_left);
  record->conf.threatmate_node = std::max(record->conf.threatmate_node,
					 root_conf.threatmate_node);
  record->conf.checkmate_node = std::max(record->conf.checkmate_node,
					 root_conf.checkmate_node);
  record->conf.defense_checkmove_count
    = std::max(record->conf.defense_checkmove_count,
	       root_conf.defense_checkmove_count);
  record->conf.defense_checkmate_node
    = std::max(record->conf.defense_checkmate_node,
	       root_conf.defense_checkmate_node);

  record->result = record->moves.empty() ? CHECKMATE : WORST_DEFENSE;
}

bool osl::brinkmate::
Searcher::defense(BrinkmateRecord *record,
		   Move todo, int depth, int defense_check)
{
  using namespace move_classifier;
  const bool is_check = PlayerMoveAdaptor<Check>::isMember(*state, todo);
  if (is_check && (root_conf.defense_checkmove_count <= defense_check))
  {
    record->result = betterForDefense(record->result, BRINKMATE);
    return false;
  }

  if (verbose >= report_do_undo)
    std::cerr << std::string(depth,'+') << todo << "\n";
  record->is_visited = true;
  move_stack.push(*state, todo);
  const BrinkmateResult result 
    = attack(depth+1, is_check ? defense_check : defense_check+1);
  move_stack.pop();
  record->is_visited = false;

  assert(isSearchResult(result));
  record->result = betterForDefense(record->result, result);

  if (! isAttackSuccess(result))
  {
    if (verbose >= report_do_undo)
      std::cerr << "defend\n";
    return true;
  }
  return false;
}


osl::brinkmate::BrinkmateResult osl::brinkmate::
Searcher::defense(int depth, int defense_check)
{
  ++count;
  assert(alt(state->getTurn()) == table.attacker);
  if (isWinningState(0))
    return INVERSE_CHECKMATE;
  const int depth_left = depthLeft(depth, defense_check);
  const bool in_check = EffectUtil::isKingInCheck(state->getTurn(), *state);

  if (depth_left <= 0)
  {
    if (in_check)
    {
      MoveVector all_moves;
      LegalMoves::generate(*state, all_moves);
      if (all_moves.empty())
	return CHECKMATE;	// XXX: stalemate
    }
    return NOT_BRINKMATE;
  }
  
  BrinkmateRecord *record = table.allocate(state->getHash());
  if (record->is_visited)
    return LOOP_DETECTION;
  if (provedByRecord(depth_left, *record))
    return record->result;
  if (disprovedByRecord(depth_left, *record))
    return record->result;

  setUpDefense(depth_left, record);

  if (record->best_move.isNormal() 
      && defense(record, record->best_move, depth, defense_check))
    return record->result;
  for (BrinkmateRecord::vector_t::const_iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    if (defense(record, *p, depth, defense_check))
      return record->result;
  }

  const ProofDisproof attack_back
    = testWinningState(root_conf.defense_checkmate_node);
  if (attack_back.isCheckmateSuccess())
  {
    if (verbose >= report_do_undo)
      std::cerr << "attack_back\n";
    record->conf.depth = max_threshold;
    record->conf.threatmate_node = max_threshold;
    record->conf.checkmate_node = max_threshold;
    record->result = INVERSE_CHECKMATE;
    return record->result;
  }
  else if (attack_back.isUnknown())
  {
    record->result = betterForDefense(record->result, BRINKMATE);
  }
  if ((record->result == CHECKMATE) && (! in_check))
    record->result = BRINKMATE;
  return record->result;
}

bool osl::brinkmate::
Searcher::isEffectiveDefense(Move move)
{
  using namespace checkmate;
  const Player attacker = alt(move.player());
  const checkmate_t::table_t& table = checkmator.getTable(attacker);
  const CheckHashRecord *record 
    = table.find(state->getHash().newHashWithMove(Move::PASS(alt(attacker))));

  move_stack.push(*state, move);
  bool checkmate = false;
  // oracle だけで詰むか
  checkmate = isWinningState(0);

  // 玉の8近傍が変化した場合はoracle が適用されないので手動で
  if ((! checkmate) && (move.ptype() != KING)
      && record && record->proofDisproof().isCheckmateSuccess())
  {
    if (attacker == BLACK)
    {
      Move best_move;
      checkmate::ProofOracleAttack<BLACK> oracle(record);
      OracleProverLight<BLACK> prover;
      checkmate = prover.proofWin(*state, oracle, best_move);
    }
    else
    {
      Move best_move;
      ProofOracleAttack<WHITE> oracle(record);
      OracleProverLight<WHITE> prover;
      checkmate = prover.proofWin(*state, oracle, best_move);
    }
  }

  // 一手詰みはあるか
  if (! checkmate)
  {
    checkmate = isWinningState(1);
  }
  move_stack.pop();

  return ! checkmate;
}

const osl::checkmate::ProofDisproof osl::brinkmate::
Searcher::testThreatmateState()
{
  state->changeTurn();

  const HashKey& threatmate_hash = state->getHash();
  const PathEncoding threatmate_path(state->getTurn());

  AttackOracleAges age;
  Move threatmate_move;
  const bool threatmate0
    = checkmator.isWinningState(0, *state, threatmate_hash, 
				threatmate_path, threatmate_move, age);
  const bool threatmate 
    = (threatmate0 
       || (checkmator.isWinningState(root_conf.threatmate_node, *state, 
				     threatmate_hash, 
				     threatmate_path, threatmate_move, age)));
  const checkmate_t::table_t& table = checkmator.getTable(state->getTurn());
  const CheckHashRecord *record = table.find(state->getHash());
  assert(threatmate || record);
  
  state->changeTurn();

  if (threatmate)
    return ProofDisproof::Checkmate();
  return record->proofDisproof();
}

const osl::checkmate::ProofDisproof osl::brinkmate::
Searcher::testWinningState(int node)
{
  const HashKey& hash = state->getHash();
  const PathEncoding path(state->getTurn());

  AttackOracleAges age;
  Move checkmate_move;
  const bool checkmate0
    = checkmator.isWinningState(0, *state, hash, path, checkmate_move, age);
  const bool checkmate 
    = (checkmate0 
       || (checkmator.isWinningState(node, *state, hash, 
				     path, checkmate_move, age)));


  const checkmate_t::table_t& table = checkmator.getTable(state->getTurn());
  const CheckHashRecord *record = table.find(state->getHash());
  assert(checkmate || (node == 0) || record);
  if (checkmate)
    return ProofDisproof::Checkmate();
  if (node == 0)
    return ProofDisproof::Unknown();
  return record->proofDisproof();
}

bool osl::brinkmate::
Searcher::isThreatmateState()
{
  return testThreatmateState().isCheckmateSuccess();
}

bool osl::brinkmate::
Searcher::isWinningState(int node)
{
  return testWinningState(node).isCheckmateSuccess();
}


bool osl::brinkmate::
Searcher::provedByRecord(int depth_left, const BrinkmateRecord& record) const
{
  if (record.result == CHECKMATE)
    return true;
  if (record.result != BRINKMATE)
    return false;
  return (record.conf.depth >= depth_left)
    && (record.conf.defense_checkmove_count 
	>= root_conf.defense_checkmove_count)
    && (record.conf.defense_checkmate_node
	>= root_conf.defense_checkmate_node);
}

bool osl::brinkmate::
Searcher::disprovedByRecord(int depth_left, const BrinkmateRecord& record) const
{
  if (record.result == INVERSE_CHECKMATE)
    return true;
  if (record.result != NOT_BRINKMATE)
    return false;
  return (record.conf.depth >= depth_left)
    && (record.conf.threatmate_node >= root_conf.threatmate_node)
    && (record.conf.checkmate_node >= root_conf.checkmate_node);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
