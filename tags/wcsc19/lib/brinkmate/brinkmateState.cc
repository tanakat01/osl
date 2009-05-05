/* brinkmateState.cc
 */
#include "osl/brinkmate/brinkmateState.h"
#include "osl/state/hashEffectState.h"

osl::brinkmate::
BrinkmateState::BrinkmateState()
  : checkmator(0)
{
  defense_check.push(0);
}

osl::brinkmate::
BrinkmateState::~BrinkmateState()
{
}

void osl::brinkmate::
BrinkmateState::init(const NumEffectState& s)
{
  history.setRoot(s);
  path = PathEncoding(s.getTurn());
}

void osl::brinkmate::
BrinkmateState::init(checkmate_t& c)
{
  checkmator = &c;
}

void osl::brinkmate::
BrinkmateState::push(Move todo, bool is_defense_check)
{
  history.makeMove(todo);
  moves.push(todo);
  path.pushMove(todo);
  defense_check.push(defense_check.top()+is_defense_check);
}

void osl::brinkmate::
BrinkmateState::pop()
{
  const Move last_move = moves.lastMove();
  history.unmakeMove();
  moves.pop();
  path.popMove(last_move);
  defense_check.pop();
}

bool osl::brinkmate::
BrinkmateState::isEffectiveDefense(Move move)
{
  using namespace checkmate;
  const Player attacker = alt(move.player());
  const checkmate_t::table_t& table = checkmator->getTable(attacker);
  const CheckHashRecord *record 
    = table.find(HashKey(history.state()).newHashWithMove(Move::PASS(alt(attacker))));

  push(move, false);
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
      NumEffectState tmp = state();
      checkmate = prover.proofWin(tmp, oracle, best_move);
    }
    else
    {
      Move best_move;
      ProofOracleAttack<WHITE> oracle(record);
      OracleProverLight<WHITE> prover;
      NumEffectState tmp = state();
      checkmate = prover.proofWin(tmp, oracle, best_move);
    }
  }

  // 一手詰みはあるか
  if (! checkmate)
  {
    checkmate = isWinningState(1);
  }
  pop();

  return ! checkmate;
}

const osl::checkmate::ProofDisproof osl::brinkmate::
BrinkmateState::testThreatmateState(int node)
{
  if ((depth() / 2) == 0)
    node *= 20;
  else if ((depth() / 2) == 1)
    node *= 2;

  history.makeMovePass();

  const HashKey threatmate_hash(state());
  const PathEncoding threatmate_path(state().getTurn());

  AttackOracleAges age;
  Move threatmate_move;
  HashEffectState hstate(state());
  const bool threatmate0
    = checkmator->isWinningState(0, hstate, threatmate_hash, 
				threatmate_path, threatmate_move, age);
  const bool threatmate 
    = (threatmate0 
       || (checkmator->isWinningState(node, hstate, threatmate_hash, 
				     threatmate_path, threatmate_move, age)));
  const checkmate_t::table_t& table = checkmator->getTable(state().getTurn());
  const CheckHashRecord *record = table.find(HashKey(state()));
  assert(threatmate || record);
  
  history.unmakeMovePass();

  if (threatmate)
    return ProofDisproof::Checkmate();
  return record->proofDisproof();
}

const osl::checkmate::ProofDisproof osl::brinkmate::
BrinkmateState::testWinningState(int node)
{
  if ((depth() / 2) == 0)
    node *= 8;
  else if ((depth() / 2) == 1)
    node *= 2;
  
  const HashKey hash(state());
  
  AttackOracleAges age;
  Move checkmate_move;
  NumEffectState tmp = state();
  const bool checkmate0
    = checkmator->isWinningState(0, tmp, hash, path, checkmate_move, age);
  const bool checkmate 
    = (checkmate0 
       || (checkmator->isWinningState(node, tmp, hash, 
				     path, checkmate_move, age)));

  const checkmate_t::table_t& table = checkmator->getTable(state().getTurn());
  const CheckHashRecord *record = table.find(HashKey(state()));
  assert(checkmate || (node == 0) || record);
  if (checkmate)
    return ProofDisproof::Checkmate();
  if (node == 0)
    return ProofDisproof::Unknown();
  return record->proofDisproof();
}

bool osl::brinkmate::
BrinkmateState::isThreatmateState(int node)
{
  return testThreatmateState(node).isCheckmateSuccess();
}

bool osl::brinkmate::
BrinkmateState::isWinningState(int node)
{
  return testWinningState(node).isCheckmateSuccess();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
