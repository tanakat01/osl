/* defense.cc
 */
#include "osl/category/defense.h"
#include "osl/category/categoryEnv.h"
#include "osl/pieceEval.h"
#include "osl/effectUtil.h"
#include "osl/moveStack.h"

namespace osl
{
  namespace category
  {
DEF_CATEGORY_TABLE(PtypePtypeProbTable, AddSupport);
DEF_CATEGORY_TABLE(PieceValueTable, AntiPromotion);
DEF_CATEGORY_TABLE(PieceValueTable, AddEffectToLastEffect);
  }
}

struct osl::category::AddSupport::Test
{
  const CategoryEnv::effect_state_t *state;
  PtypeO ptypeo;
  Position supportFrom;
  int pieceValue;
  bool *result;
  size_t *index;
  Test(const CategoryEnv::effect_state_t *s, Move m, 
       int val, bool *r, size_t *i)
    : state(s), ptypeo(getPtypeO(m)), supportFrom(getTo(m)), 
      pieceValue(val), result(r), index(i)
  {
  }
  void operator()(Piece p)
  {
    const Player opponent = alt(getOwner(p));
    const Position target = getPosition(p);
    if (state->hasEffectBy(opponent, target)
	&& state->hasEffectFromTo(ptypeo, supportFrom, target))	// fixme: open attack
    {
      const bool supported = state->hasEffectBy(getOwner(p), target);
      const Piece attacker 
	= EffectUtil::cheapestPiece(opponent, *state, target);
      *result = true;
      *index = probTable.getIndex(getPtype(p), supported, getPtype(attacker),
				 pieceValue);
    }
  }
};

template std::pair<bool,size_t> osl::category::
AddSupport::getIndexIfByPlayer<osl::BLACK>(const CategoryEnv&, Move, int);
template std::pair<bool,size_t> osl::category::
AddSupport::getIndexIfByPlayer<osl::WHITE>(const CategoryEnv&, Move, int);

/**
 * move が，敵の利きのある味方の駒に利きをつける
 */
template<osl::Player P>
std::pair<bool,size_t> osl::category::
AddSupport::getIndexIfByPlayer(const CategoryEnv& env, Move move, int pieceValue)
{
  bool match = false;
  size_t index = 0;
  Test t(env.state, move, pieceValue, &match, &index);
  (*env.state).template forEachOnBoard<P,ROOK,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,BISHOP,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,GOLD,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,SILVER,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,KNIGHT,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,LANCE,Test>(t);
  if (match)
    return std::make_pair(true,index);
  (*env.state).template forEachOnBoard<P,PAWN,Test>(t);
  if (match)
    return std::make_pair(true,index);
  return std::make_pair(false,0u);
}

std::pair<bool,size_t> osl::category::
AddSupport::getIndexIf(const CategoryEnv& env, Move move, int pieceValue)
{
  if (getPlayer(move) == BLACK)
    return getIndexIfByPlayer<BLACK>(env, move, pieceValue);
  else
    return getIndexIfByPlayer<WHITE>(env, move, pieceValue);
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
    const Piece attacked = state.getPieceOnBoard(lastAttack);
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
  env.state->forEachEffectOfPiece(env.state->getPieceOnBoard(lastTo), action);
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
      
      if ((env.state->getPieceOnBoard(focus) == PIECE_EMPTY)
	  && (! env.state->hasEffectBy(alt(opponent), focus)))
      {
	const Piece promoter = 
	  EffectUtil::promotablePiece(opponent, *env.state, focus); 
	if (isPiece(promoter) 
	    && canPromote(getPtype(promoter))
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
