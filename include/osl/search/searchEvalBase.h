/* searchEvalBase.h
 */
#ifndef _SEARCHEVALBASE_H
#define _SEARCHEVALBASE_H

#include "osl/eval/evalTraits.h"
namespace osl
{
  namespace search
  {
    class DrawEval
    {
      int draw_value;
    protected:
      ~DrawEval() {}
    public:
      DrawEval() : draw_value(0)
      {
      }
      void setDrawValue(int value) 
      {
	draw_value = value;
      }
      int drawValue() const { return draw_value; }
    };
    template <class EvalT>
    struct SearchEvalBase : public DrawEval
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
      /**
       * 勝の値.
       */
      static int winValue(Player P) 
      {
	return minusInfty(alt(P)) - eval::delta(P)*2;
      }
      /**
       * 駒得するループまたは相手の王手千日手の値 (ほぼ勝)
       */
      static int loopWinValue(Player P) 
      {
	return minusInfty(alt(P)) - eval::delta(P)*4;
      }
      /**
       * 探索して意味がある範囲
       */
      static int windowMax(Player P) 
      {
	return loopWinValue(P);
      }
      /**
       * 勝かどうか. loopWinValueも含める
       */
      static int isWinValue(Player P, int val) 
      {
	return eval::notLessThan(P, val, loopWinValue(P));
      }
      static int winThreshold(Player P) 
      {
	return loopWinValue(P) - eval::delta(P)*3;
      }
    };
  } // namespace search
} // namespace osl

#endif /* _SEARCHEVALBASE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
