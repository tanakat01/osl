/* capture.h
 */
#ifndef _CAPTURE_H
#define _CAPTURE_H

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
     * Capture のための準備
     */
    struct CaptureCommon : public StandardProbabilityCategory
    {
      static const PieceValueTable probTable;
      static const int minProb() { return 89; }
    };
    /**
     * 普通の capture
     * @param PTYPE この種類の駒を取る
     */
    template <Ptype PTYPE>
    struct Capture : public CaptureCommon
    {
      BOOST_STATIC_ASSERT(PtypeTraits<PTYPE>::isBasic);	// 手抜き
      static const char *getName();
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Ptype target = getCapturePtype(move);
	return (target != PTYPE_EMPTY) && (unpromote(target) == PTYPE);
      }
      static void generate(const CategoryEnv& env, MoveVector& out);
    };

    /**
     * 直前の直前の自分の指手を続けるもののうち駒をとるもの
     * とりあえず Capture の表を借りる
     */
    struct ContinueCapture : public StandardProbabilityCategory
    {
      static const PieceValueTable& probTable;
      // static int fixedProb() { return 325; }
      static const int minProb() { return CaptureCommon::minProb(); }
      static const char *getName() { return "ContinueCapture"; }
      static bool isEffective(const CategoryEnv& env)
      {
	return env.history->hasLastMove(2);
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! isEffective(env))
	  return false;
	const Move lastLastMove=env.history->lastMove(2);
	return (getFrom(move) == getTo(lastLastMove)) 
	  && (getCapturePtype(move) != PTYPE_EMPTY);
      }
      struct PositionAction;
      static void generate(const CategoryEnv& env, MoveVector& out);
    };

  } // namespace category
} // namespace osl

#endif /* _CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
