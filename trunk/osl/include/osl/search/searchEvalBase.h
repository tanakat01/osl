/* searchEvalBase.h
 */
#ifndef _SEARCHEVALBASE_H
#define _SEARCHEVALBASE_H

#include "osl/eval/evalTraits.h"
namespace osl
{
  namespace search
  {
    template <class EvalT>
    struct SearchEvalBase
    {
      typedef EvalT eval_t;
      /** 
       * 元は Player が template 引数だったが，inline 展開される場合，
       * 同じコードが出るはずなので，呼び出す時の綺麗さを優先する
       */
      static int minusInfty(Player P)
      {
	if (P == BLACK)
	  return eval_t::template minusInfty<BLACK>();
	else
	  return eval_t::template minusInfty<WHITE>();
      }
      static int delta(Player P)
      {
	if (P == BLACK)
	  return EvalTraits<BLACK>::delta;
	else
	  return EvalTraits<WHITE>::delta;
      }
      static int winValue(Player P) 
      {
	return minusInfty(alt(P)) - delta(P)*2;
      }
      static int isWinValue(Player P, int val) 
      {
	return eval::notLessThan(P, val, winValue(P));
      }
      static int winThreshold(Player P) 
      {
	return winValue(P) - delta(P)*3;
      }
    };
  } // namespace search
} // namespace osl

#endif /* _SEARCHEVALBASE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
