/* defense.h
 */
#ifndef _CATEGORY_DEFENSE_H
#define _CATEGORY_DEFENSE_H

#include "osl/category/escape.h"

namespace osl
{
  namespace category
  {
    /**
     * 効きを付けて守る手
     * FIXME:
     * - 取り返し値を使いたいが escape の表だと確率が高すぎて逆効果
     * - 攻撃駒の価値と守備駒の価値の差を加えるべき
     */
    struct AddSupport : public FixedProbabilityCategory
    {
      static const int fixedProb() { return 850; }
      // static const PieceValueTable& probTable;
      // static const int minProb() { return 292; }
      static const char *getName() { return "AddSupport"; }
      struct Test;
      static bool isInCategory(const CategoryEnv& env, Move move);
      template <Player P>
      static bool isInCategory(const CategoryEnv& env, Move move);
    };

    /**
     * 利きをつけて守る手
     * 確率は escape を借りる 
     * FIXME: 味方を守るのは AddSupport! に任せて
     * 空白(と敵の駒?) を考える
     */
    struct AddEffectToLastEffect : public StandardProbabilityCategory
    {
      static const PieceValueTable& probTable;
      static const int minProb() { return EscapeCommon::minProb(); }
      static const char *getName() { return "AddEffectToLastEffect"; }
      struct CheckEffect;
      static bool isInCategory(const CategoryEnv& env, Move move);
    };

    /**
     * 成りを防ぐ手
     */
    struct AntiPromotion : public FixedProbabilityCategory
    {
      static const int fixedProb() { return 650; }
      static const char *getName() { return "AntiPromotion"; }
      struct Test;
      static bool isInCategory(const CategoryEnv& env, Move move);
    };
    
  } // namespace category
} // namespace oslb


#endif /* _CATEGORY_DEFENSE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
