/* defense.cc
 */
#include "osl/category/defense.h"
#include "osl/pieceEval.h"

// const osl::category::PieceValueTable& osl::category::AddSupport::probTable
// (osl::category::Escape::probTable);
const osl::category::PieceValueTable& osl::category::AddEffectToLastEffect::probTable
(osl::category::EscapeCommon::probTable);

struct osl::category::AddSupport::Test
{
  const CategoryEnv::effect_state_t *state;
  PtypeO ptypeo;
  Position supportFrom;
  bool *result;
  Test(const CategoryEnv::effect_state_t *s, Move m, bool *r)
    : state(s), ptypeo(getPtypeO(m)), supportFrom(getTo(m)), result(r)
  {
  }
  void operator()(Piece p)
  {
    const Player opponent = alt(getOwner(p));
    const Position target = getPosition(p);
    if (state->hasEffectBy(opponent, target)
	&& state->hasEffectFromTo(ptypeo, supportFrom, target))
    {
      // 複数の駒の効きがある場合は運次第
      const Piece attacker = state->hasEffectPiece(opponent, target);
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	*result = true;
    }
    
  }
};

template bool osl::category::
AddSupport::isInCategory<osl::BLACK>(const CategoryEnv&, Move);
template bool osl::category::
AddSupport::isInCategory<osl::WHITE>(const CategoryEnv&, Move);

template<osl::Player P>
bool osl::category::
AddSupport::isInCategory(const CategoryEnv& env, Move move)
{
  bool result = false;
  Test t(env.state, move, &result);
  (*env.state).template forEachOnBoard<P,ROOK,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,BISHOP,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,GOLD,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,SILVER,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,KNIGHT,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,LANCE,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,PAWN,Test>(t);
  return result;
}

bool osl::category::
AddSupport::isInCategory(const CategoryEnv& env, Move move)
{
  if (getPlayer(move) == BLACK)
    return isInCategory<BLACK>(env, move);
  else
    return isInCategory<WHITE>(env, move);
}

struct osl::category::AddEffectToLastEffect::CheckEffect
{
  bool *result;
  const BitSimpleState& state;
  Move move;
  CheckEffect(bool *r, const BitSimpleState& s, Move m)
    : result(r), state(s), move(m)
  {
  }
  template <Player P>
  void doAction(Piece piece, Position lastAttack)
  {
    if (! isOnBoard(lastAttack))
      return;
    const Piece attacked = state.getPieceAt(lastAttack);
    if (((attacked == PIECE_EMPTY) // 敵の駒を含める場合もあまり変わらないので後で追求
	 || (getOwner(attacked) == state.getTurn()))
	&& state.hasEffectFromTo(getPtypeO(move), getTo(move), lastAttack))
      *result = true;
  }
};
bool osl::category::AddEffectToLastEffect::
isInCategory(const CategoryEnv& env, Move move)
{
  if (! env.history->hasLastMove()) 
    return false;
  const Move lastMove=env.history->lastMove();
  const Position lastTo = getTo(lastMove);
  if (lastTo==getTo(move))
    return false;		// TakeBack は除く
  bool result = false;
  CheckEffect action(&result, *env.state, move);
  env.state->forEachEffectOfPiece(env.state->getPieceAt(lastTo), action);
  return result;
}

bool osl::category::AntiPromotion::
isInCategory(const CategoryEnv& env, Move move)
{
  const Player opponent = alt(env.state->getTurn());
  for (int x=1; x<9; ++x)
  {
    int ymin, ymax;
    if (opponent == BLACK)
    {
      ymin = 1;
      ymax = 4;
    }
    else 
    {
      ymin = 7;
      ymax = 9;
    }
    for (int y=ymin; y<ymax; ++y)
    {
      const Position focus = newPosition(x, y);	// ここへの成りを防ぐ
      assert(canPromotePosition(opponent, focus));
      
      if ((env.state->getPieceAt(focus) == PIECE_EMPTY)
	  && env.state->hasEffectBy(opponent, focus)
	  && (! env.state->hasEffectBy(alt(opponent), focus)))
      {
	// 全部の piece を得るには?
	const Piece promoter = env.state->hasEffectPiece(opponent, focus); 
	if (canPromote(getPtype(promoter))
	    && env.state->hasEffectFromTo(getPtypeO(move), getTo(move),
					  focus))
	return true;
      }
    }
  }
  return false;
};

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
