/* escape.h
 */
#ifndef _ESCAPE_H
#define _ESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/moveStack.h"
#include <boost/static_assert.hpp>
namespace osl
{
  namespace category
  {
    /**
     * Escape のための準備クラス
     */
    struct EscapeCommon : public StandardProbabilityCategory
    {
      static const PieceValueTable probTable;
      static const int minProb() { return 292; }
      struct Generator;
    };
    /**
     * 普通の escape.
     * 効きを付けて守る手は別のカテゴリ
     * FIX: 
     * - isInCategory では相駒や攻撃駒を取る手はチェックしていない
     * @param PTYPE この種類の駒が逃げる
     */
    template <Ptype PTYPE>
    struct Escape : public EscapeCommon
    {
      BOOST_STATIC_ASSERT(PtypeTraits<PTYPE>::isBasic);	// 手抜き
      static const char *getName();
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Position from = getFrom(move);
	return (unpromote(getPtype(move)) == PTYPE)
	  && env.state->hasEffectBy(alt(getPlayer(move)),from);
      }
      static void generate(const CategoryEnv& env, MoveVector& out);
    };

    /**
     * 直前の駒による(openでない)attackをかけられた駒が動く
     * FIXME: 
     * - isInCategory では逃げているかどうかはチェックしていない
     * - 本当は直前の攻撃が深刻かどうかを取り返し値を見て評価すべき
     * - とりあえず Escape の表を借りている
     */
    struct ImmediateEscape : public StandardProbabilityCategory
    {
      static const PieceValueTable& probTable;
      static const int minProb() { return EscapeCommon::minProb(); }
      // static int fixedProb() { return 437; }
      static const char *getName() { return "Escape!"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (!env.history->hasLastMove()) 
	  return false;
	if (getFrom(move)==OFFBOARD) 
	  return false;
	const Move lastMove=env.history->lastMove();
	return env.state->hasEffectFromTo
	  (getPtypeO(lastMove),getTo(lastMove),getFrom(move));
      }
      struct PositionAction;
      static void generate(const CategoryEnv& env, MoveVector& out);
    };


  } // namespace category
} // namespace osl

#endif /* _ESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
