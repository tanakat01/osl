#ifndef _ADDITIONAL_EFFECT_H
#define _ADDITIONAL_EFFECT_H
#include "osl/state/numEffectState.h"
namespace osl
{
  namespace container
  {
    class PieceVector;
  }
  namespace effect_util
  {
    using container::PieceVector;
    /**
     * 間接利きを求める
     */
    struct AdditionalEffect
    {
    private:
      static void find(const NumEffectState&, Position target, 
		       const PieceVector& direct_effects,
		       PieceVector& black, PieceVector& white);
    public:
      /**
       * target に対する間接利きのある Piece を black, white に求める
       */
      static void find(const NumEffectState&, Position target, 
		       PieceVector& black, PieceVector& white);
      static void count(const NumEffectState&, Position target,
			int& black, int& white);
      static int count(const NumEffectState& state, Player pl, Position target)
      {
	int black, white;
	count(state, target, black, white);
	return (pl == BLACK) ? black : white;
      }
    };
  } // namespace effect_util
} // namespace osl

#endif /* _INDIRECTEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
