/* simplePredictor.h
 */
#ifndef _SIMPLE_PREDICTOR_H
#define _SIMPLE_PREDICTOR_H
#include "osl/state/numEffectState.h"
#include "osl/player.h"

namespace osl
{
  namespace enter_king
  {
    // 24点法での入玉を予測/判定
    // 27点法の宣言勝ちには未対応
    // - 点数の差替と敵陣の駒数への対応が必要
    static const int winning_threshold_black = 24; //28
    static const int winning_threshold_white = 24; //27
  
    class SimplePredictor {
    public:
      template<Player Turn>
      double getProbability(const osl::state::NumEffectState& state);
      double getProbability(const osl::state::NumEffectState& state, const Player Turn);
      template <Player Turn>
      bool predict(const osl::state::NumEffectState& state, double threshold=0.5);
      bool predict(const osl::state::NumEffectState& state, const Player Turn, double threshold=0.5);
    };
  } //namespace enter_king
} //namespace osl
#endif /* _SIMPLE_PREDICTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
