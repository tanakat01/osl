#include "osl/brinkmate/searcher.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_classifier/check.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/container/moveVector.h"
#include <iostream>
#include <string>

osl::brinkmate::
Searcher::Searcher(Player /*attack*/, bool verbose)
  : checkmator(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT*64),
    verbose(verbose)
{
}

osl::brinkmate::
Searcher::~Searcher()
{
}

bool osl::brinkmate::
Searcher::search(HashEffectState& state, int depth)
{
  int max_threatmate = 65536*16;
  int t = 100;
  int c = 200;
  while (true)
  {
    std::cerr << "threatmate threshold " << t << "\n";
    for (int i=1; i<=depth; i+=2)
    {
      std::cerr << "depth " << i << "\n";
      if (search(state, i, t, c, 0, 100))
	return true;
    }
    if (t > max_threatmate)
      break;
    t*=2;
    c*=2;
  }
  return false;
}

bool osl::brinkmate::
Searcher::search(HashEffectState& state,
		 int depth, int tnode, int cnode,
		 int dcm, int rnode)
{
  this->state = &state;
  this->depth = depth;
  this->threatmate_node = tnode;
  this->checkmate_node = cnode;
  this->defense_checkmove_count = dcm;
  this->defense_checkmate_node = rnode;

  // test root threatmate by defender

  // attack
  const bool success = attack(0);

  return success;
}

bool osl::brinkmate::
Searcher::attack(int depth)
{
  // assert(state->getTurn() == table.getAttacker());
  if (isWinningState(checkmate_node))
    return true;
  if (depth >= this->depth)
    return false;
  
  MoveVector all_moves;
  LegalMoves::generate(*state, all_moves);
  
  MoveVector moves;
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    using namespace osl::move_classifier;
    if (PlayerMoveAdaptor<Check>::isMember(*state, *p))
    {
      // check
      moves.push_back(*p);
      continue;
    }

    // threat
    move_stack.push(*state, *p);

    if (isThreatmateState())
      moves.push_back(*p);

    move_stack.pop();
  }

  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (verbose)
      std::cerr << std::string(depth,'+') << *p << "\n";
    move_stack.push(*state, *p);

    const bool success = defense(depth+1);
    move_stack.pop();

    if (success)
    {
      if (verbose)
	std::cerr << "threat\n";
      return true;
    }
  }
  
  return false;
}

bool osl::brinkmate::
Searcher::defense(int depth)
{
  // assert(alt(state->getTurn()) == table.getAttacker());
  if (isWinningState(0))
    return false;
  
  MoveVector all_moves;
  LegalMoves::generate(*state, all_moves);
  if (all_moves.empty())
    return true;
  if (depth >= this->depth)
    return false;
  
  MoveVector moves;
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    // some forward pruning and sort here

    move_stack.push(*state, *p);

    if ((! isWinningState(0)) && (! isWinningState(1)))
    {
      moves.push_back(*p);
    }

    move_stack.pop();
  }

  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (verbose)
      std::cerr << std::string(depth,'+') << *p << "\n";

    move_stack.push(*state, *p);
    const bool attack = this->attack(depth+1);
    move_stack.pop();

    const bool attack_back 
      = attack && isWinningState(defense_checkmate_node);

    if ((! attack) || attack_back)
    {
      if (verbose)
	std::cerr << "defend\n";
      return false;
    }
  }
  
  return true;
}

bool osl::brinkmate::
Searcher::isThreatmateState()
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
       || (checkmator.isWinningState(threatmate_node, *state, threatmate_hash, 
				     threatmate_path, threatmate_move, age)));

  state->changeTurn();
  return threatmate;
}

bool osl::brinkmate::
Searcher::isWinningState(int node)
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

  return checkmate;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
