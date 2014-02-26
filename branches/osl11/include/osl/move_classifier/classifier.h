/* classifier.h
 */
#ifndef OSL_MOVE_CLASSIFIER_CLASSIFIER_H
#define OSL_MOVE_CLASSIFIER_CLASSIFIER_H
#include "osl/state/numEffectState.h"
namespace osl
{
  namespace move_classifier
  {
    struct Classifier
    {
      static bool isSafeMove(const NumEffectState& state, Move move)
#ifdef __GNUC__
	__attribute__ ((pure))
#endif
	;
      static bool isCheck(const NumEffectState& state, Move move)
#ifdef __GNUC__
	__attribute__ ((pure))
#endif
	;
    };
  }
  using move_classifier::Classifier;
}

#endif /* OSL_MOVE_CLASSIFIER_CLASSIFIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
