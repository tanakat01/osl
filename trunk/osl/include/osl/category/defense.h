/* defense.h
 */
#ifndef _CATEGORY_DEFENSE_H
#define _CATEGORY_DEFENSE_H

#include "osl/category/categoryTraits.h"
#include "osl/category/ptypePtypeProbTable.h"

namespace osl
{
  namespace category
  {
    /**
     * 効きを付けて守る手
     */
    struct AddSupport : public TableProbabilityCategory
    {
      static PtypePtypeProbTable probTable;
      static const char *getName() { return "AddSupport"; }
      struct Test;
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int pieceValue);
      template <Player P>
      static std::pair<bool,size_t> 
      getIndexIfByPlayer(const CategoryEnv& env, Move move, int pieceValue);
    };

    /**
     * 利きをつけて守る手
     * 確率は escape を借りる 
     * FIXME: 味方を守るのは AddSupport! に任せて
     * 空白(と敵の駒?) を考える
     */
    struct AddEffectToLastEffect : public StandardProbabilityCategory
    {
      static PieceValueTable probTable;
      static const char *getName() { return "AddEffectToLastEffect"; }
      struct CheckEffect;
      static bool isInCategory(const CategoryEnv& env, Move move);
    };

    /**
     * 成りを防ぐ手
     */
    struct AntiPromotion : public StandardProbabilityCategory
    {
      static PieceValueTable probTable; // 650; 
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
