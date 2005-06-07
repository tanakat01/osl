/* defense.cc
 */
#include "osl/category/defense.h"
#include "osl/category/categoryEnv.h"
#include "osl/eval/pieceEval.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/effect_util/effectUtil.tcc"
#include "osl/container/moveStack.h"
#include "osl/state/simpleState.tcc"

namespace osl
{
  namespace category
  {
DEF_CATEGORY_TABLE_IP(PtypePtypeProbTable, AddSupport);
DEF_CATEGORY_TABLE_IP(PieceValueTable, AntiPromotion);
DEF_CATEGORY_TABLE_IP(PtypePtypeProbTable, AddEffectToLastEffect);
  }
}

struct osl::category::AddSupport::Test
{
  const CategoryEnv::effect_state_t *state;
  Player turn;
  Position except_for;

  Piece result;
  bool supported;
  int value;
  Test(const CategoryEnv::effect_state_t *s, Player t, Position e)
    : state(s), turn(t), except_for(e),
      result(Piece::EMPTY()), supported(1), value(0)
  {
  }
  /**
   * @param pos move が利きをつけたposition
   */
  void operator()(Position pos)
  {
    if (pos == except_for)
      return;
    
    const Piece target = state->getPieceAt(pos);
    assert(target.isPiece());
    if ((target.owner() == turn)
	&& state->hasEffectBy(alt(turn), pos))
    {
      update(pos, target);
    }
  }
  /**
   * 複数の駒に利きをつける場合の選択:
   * - 自分の利きがない駒優先
   * - 価値が高い駒優先
   */
  void update(Position pos, Piece target)
  {
    const bool supported = state->hasEffectBy(turn, pos);
    if ((! this->supported) && supported)
      return;
    const int targetVal = eval::Ptype_Eval_Table.value(target.ptype());
    if (((! supported) && this->supported)
	|| (targetVal > value))
    {
      result = target;
      this->supported = supported;
      value = targetVal;
    }
  }
};

/**
 * move が，敵の利きのある味方の駒に利きをつける
 * fixme: open attack による守りもなんとかしないと
 */
std::pair<bool,size_t> osl::category::
AddSupport::getIndexIf(const CategoryEnv& env, Move move, int piece_value)
{
  const Player turn = move.player();
  assert(env.state->getTurn() == turn);
  Test selector(env.state, turn, move.from());
  EffectUtil::forEachEffectPieceOfMove(*env.state, move, selector);
  if (! selector.result.isPiece())
    return std::make_pair(false,0u);
    
  const Piece attacker 
    = EffectUtil::cheapestPiece(alt(turn), *env.state, 
				selector.result.position());
  const size_t index
    = probTable.getIndex(selector.result.ptype(), selector.supported, 
			 attacker.ptype(), piece_value);
  return std::make_pair(true, index);
}

struct osl::category::AddEffectToLastEffect::CheckEffect
{
  bool *result;
  const PawnMaskState& state;
  Move move;
  CheckEffect(bool *r, const PawnMaskState& s, Move m)
    : result(r), state(s), move(m)
  {
  }
  template <Player P>
  void doAction(Piece piece, Position lastAttack)
  {
    if (! lastAttack.isOnBoard())
      return;
    const Piece attacked = state.getPieceOnBoard(lastAttack);
    if (((attacked == Piece::EMPTY()) // 敵の駒を含める場合もあまり変わらないので後で追求
	 || (attacked.owner() == state.getTurn()))
	&& state.hasEffectFromTo(move.ptypeO(), move.to(), lastAttack))
      *result = true;
  }
};
std::pair<bool,size_t> 
osl::category::AddEffectToLastEffect::
getIndexIf(const CategoryEnv& env, Move move, int piece_value)
{
  const Move last_move=env.history->lastMove();
  if (! last_move.isNormal()) 
    return std::make_pair(false,0u);
  const Position last_to = last_move.to();
  if (last_to==move.to())
    return std::make_pair(false,0u); // TakeBack は除く
  bool result = false;
  CheckEffect action(&result, *env.state, move);
  env.state->forEachEffectOfPiece(env.state->getPieceOnBoard(last_to), action);
  if (! result)
    return std::make_pair(false,0u);
  const size_t index = 
    probTable.getIndex(last_move.ptype(), /*any use?*/true, 
		       move.ptype(), piece_value);
  return std::make_pair(true, index);
}

struct osl::category::AntiPromotion::Test
{
  const CategoryEnv::effect_state_t& state;
  const Player opponent;
  bool result;

  Test(const CategoryEnv::effect_state_t& s, Player o)
    : state(s), opponent(o), result(false)
  {
  }
  void operator()(Position focus)
  {
    // focus への成りを防ぐ
    if (! focus.canPromote(opponent))
      return;
      
    if ((state.getPieceOnBoard(focus) == Piece::EMPTY())
	&& (! state.hasEffectBy(alt(opponent), focus)))
    {
      const Piece promoter = 
	EffectUtil::promotablePiece(opponent, state, focus); 
      if (promoter.isPiece())
      {
	assert(canPromote(promoter.ptype()));
	result = true;
      }
    }
  }
};

bool osl::category::AntiPromotion::
isInCategory(const CategoryEnv& env, Move move)
{
  const Player opponent = alt(env.state->getTurn());
  int ymin, ymax;
  if (opponent == BLACK)
  {
    ymin = 1;
    ymax = 4;
  }
  else 
  {
    ymin = 7;
    ymax = 10;
  }
  const Ptype ptype = unpromote(move.ptype());
  const Position to = move.to();
  if ((ptype != BISHOP) && (ptype != ROOK))
  {
    const int toY = to.y();
    if (opponent == BLACK)
    {
      if (toY > ymax)		// 5-9
	return false;
    }
    else
    {
      if (toY < ymin-1)		// 1-5
	return false;
    }
  }

  Test checker(*env.state, opponent);
  EffectUtil::forEachEffectPositionOfMove(*env.state, move, checker);
  return false;
};

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
