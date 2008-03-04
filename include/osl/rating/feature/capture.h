/* capture.h
 */
#ifndef _CAPTURE_H
#define _CAPTURE_H

#include "osl/rating/feature.h"
#include "osl/eval/pieceEval.h"
#include "osl/effect_util/shadowEffect.h"
#include "osl/effect_util/additionalEffect.h"

namespace osl
{
  namespace rating
  {
    class Capture : public Feature
    {
    public:
      enum { INF = 999999 };
    private:
      int first, last;
      static const std::string name(int first, int last);
    public:
      Capture(int f, int l) : Feature(name(f, l)), first(f), last(l) {}
      static int see(const NumEffectState& state, Move move, const RatingEnv& env)
      {
	int see = PieceEval::computeDiffAfterMoveForRP(state, move);
	see = see*100/128;
	if (see < 0 && move.isDrop()) {
	  // TODO: まともなseeを作るか, ShadowEffectあたりのfeatureを整理
	  const Player player = state.getTurn();
	  const Position to = move.to();
	  const int defense = state.countEffect(alt(player),to,env.op_pin);
	  int offense = state.countEffect(player,to,env.my_pin) + (move.isDrop() ? 1 : 0);
	  if (defense >= offense)
	    offense += AdditionalEffect::count2(state, to, player);
	  if (defense >= offense)
	    offense += ShadowEffect::count2(state, to, player);
	  if (defense < offense)
	    see = 0;
	}
	return see;
      }
      bool match(const NumEffectState& state, Move move, const RatingEnv& env) const
      {
	int see = this->see(state, move, env);
	return first <= see && see < last;
      }
    };

    class ShadowEffect1 : public Feature
    {
    public:
      ShadowEffect1() : Feature("ShadowEffect1") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ShadowEffect::count2(state, move.to(), move.player()) == 1;
      }
    };

    class ShadowEffect2 : public Feature
    {
    public:
      ShadowEffect2() : Feature("ShadowEffect2") {}
      bool match(const NumEffectState& state, Move move, const RatingEnv&) const
      {
	return ShadowEffect::count2(state, move.to(), move.player()) == 2;
      }
    };

  }
}


#endif /* _CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
