/* escape.cc
 */
#include "osl/category/escape.h"
#include "osl/storeMoveAction.h"
#include "osl/generateEscapeMoves.h"
#include "osl/pieceEval.h"
#include <string>

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE(PieceValueTable, ImmediateEscape);
    template <Ptype PTYPE> 
    DEF_CATEGORY_TABLE(PieceValueTable, Escape<PTYPE>);
  }
}

struct osl::category::EscapeCommon::Generator
{
  const CategoryEnv::effect_state_t *state;
  StoreMoveAction *out;
  Generator(const CategoryEnv::effect_state_t *s, StoreMoveAction *o)
    : state(s), out(o)
  {
  }
  void operator()(Piece p)
  {
    if (state->hasEffectBy(alt(state->getTurn()),getPosition(p)))
    {
      GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	generateMoves(*state,state->getTurn(), p, *out);
#if 0
      // 成績が落ちるので別のカテゴリに移す予定 8/31
      const Piece attacker =
	state->hasEffectPiece(alt(state->getTurn()),getPosition(p));
      assert(alt(state->getTurn()) == getOwner(attacker));
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	GenerateAddEffectMoves<CategoryEnv::effect_state_t, StoreMoveAction>::
	  generateMoves(state->getTurn(), *state, getPosition(p), *out);
#endif
    }
  }
};

template struct osl::category::Escape<osl::ROOK>;
template struct osl::category::Escape<osl::BISHOP>;
template struct osl::category::Escape<osl::GOLD>;
template struct osl::category::Escape<osl::SILVER>;
template struct osl::category::Escape<osl::KNIGHT>;
template struct osl::category::Escape<osl::LANCE>;
template struct osl::category::Escape<osl::PAWN>;


template <osl::Ptype PTYPE>
void osl::category::Escape<PTYPE>::
generate(const CategoryEnv& env, MoveVector& out)
{
  StoreMoveAction store(out);
  EscapeCommon::Generator gen(env.state, &store);
  if (env.state->getTurn() == BLACK)
    (*env.state).template forEachOnBoard<BLACK,PTYPE,EscapeCommon::Generator>(gen);
  else
    (*env.state).template forEachOnBoard<WHITE,PTYPE,EscapeCommon::Generator>(gen);
}

template <osl::Ptype PTYPE>
const char * osl::category::Escape<PTYPE>::getName()
{
  static std::string name = std::string("Escape-")
    + PtypeTraits<PTYPE>::name();
  return name.c_str(); 
}


struct osl::category::ImmediateEscape::PositionAction
{
  const CategoryEnv::effect_state_t *state;
  Position attackFrom;
  StoreMoveAction *store;
  PositionAction(const CategoryEnv::effect_state_t *s, Position from,
		 StoreMoveAction *out)
    : state(s), attackFrom(from), store(out)
  {
  }
  template<Player P>
  void doAction(Piece attacker, Position pos)
  {
    const Piece p = state->getPieceAt(pos);	   // 盤の外かもしれない
    if (isPiece(p) && (getOwner(p) == state->getTurn()))
    {
      GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	generateMoves(*state, state->getTurn(), p,
		      attackFrom, *store);
#if 0
      // 成績が落ちるので別のカテゴリに移す予定 8/31
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	GenerateAddEffectMoves<CategoryEnv::effect_state_t, StoreMoveAction>::
	  generateMoves(state->getTurn(), *state, pos, *store);
#endif
    }
  }
};

void osl::category::ImmediateEscape::
generate(const CategoryEnv& env, MoveVector& out)
{
  if (! env.history->hasLastMove()) 
    return;
  const Move lastMove=env.history->lastMove();
  const Position pos = getTo(lastMove);
  const Piece attacker = env.state->getPieceOnBoard(pos);
  assert(isPiece(attacker));
  assert(getOwner(attacker) == alt(env.state->getTurn()));

  StoreMoveAction store(out);
  PositionAction a(env.state, pos, &store);
  env.state->forEachEffectOfPiece(attacker,a);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
