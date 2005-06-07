/* escape.h
 */
#ifndef _ESCAPE_H
#define _ESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/category/ptypePtypeProbTable.h"
#include "osl/container/moveStack.h"
#include "osl/effect_util/effectUtil.h"
#include <boost/static_assert.hpp>
namespace osl
{
  namespace container
  {
    class MoveLogProbVector;
  }
  namespace category
  {
    using container::MoveLogProbVector;
    /**
     * Escape のための準備クラス
     */
    struct EscapeCommon
    {
      struct Generator;
    };
    
    /**
     * 普通の escape.
     * 効きを付けて守る手は別のカテゴリ
     * FIX: 
     * - isInCategory では相駒や攻撃駒を取る手はチェックしていない
     * - 攻撃駒を取る手はcapture の範囲なので逃げる手と合駒だけを
     *   考えれば良いかもしれない
     * @param PTYPE この種類の駒が逃げる
     */
    template <Ptype PTYPE>
    struct Escape : public TableProbabilityCategory
    {
      BOOST_STATIC_ASSERT(PtypeTraits<PTYPE>::isBasic);	// 手抜き
      static Interpolator<PtypeValueTable> probTable;
      static const char *getName();
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int piece_value)
      {
	const Position from = move.from();
	const Player myself = move.player();
	const Player opponent = alt(myself);
	if ((unpromote(move.ptype()) == PTYPE)
	    && !from.isPieceStand() && env.state->hasEffectBy(opponent,from))
	{
	  const bool supported 
	    = env.state->hasEffectBy(myself, from);
	  const Piece attacker = 
	    EffectUtil::cheapestPiece(opponent, *env.state, from);
	  const size_t index = probTable.getIndex(supported,
						  attacker.ptype(),
						  piece_value);
	  return std::make_pair(true,index);
	}
	return std::make_pair(false,0u);
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out);
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   int *indices);
    };

    /**
     * 直前の駒による attack をかけられた駒が動く.
     * FIXME: 
     * - isInCategory では逃げているかどうかはチェックしていない
     * - 本当は直前の攻撃が深刻かどうかを取り返し値を見て評価すべき
     */
    struct ImmediateEscape : public TableProbabilityCategory
    {
      static Interpolator<PtypePtypeProbTable> probTable;
      static const char *getName() { return "Escape!"; }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int piece_value)
      {
	const Move last_move=env.history->lastMove();
	if (! last_move.isNormal()) 
	  return std::make_pair(false,0u);
	if (move.from()==Position::STAND()) 
	  return std::make_pair(false,0u);
	if (env.state->hasEffectTo
	    (env.state->getPieceOnBoard(last_move.to()), move.from()))
	{
	  const bool supported 
	    = env.state->hasEffectBy(env.state->getTurn(), last_move.to());
	  const size_t index = 
	    probTable.getIndex(move.ptype(), supported,
			       last_move.ptype(), piece_value);
	  return std::make_pair(true,index);
	}
	return std::make_pair(false,0u);
      }
      struct PositionAction;
      static void generate(const CategoryEnv& env, MoveLogProbVector& out);
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   int *indices);
    };


  } // namespace category
} // namespace osl

#endif /* _ESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
