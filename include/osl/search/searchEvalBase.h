/* searchEvalBase.h
 */
#ifndef _SEARCHEVALBASE_H
#define _SEARCHEVALBASE_H

#include "osl/eval/evalTraits.h"

namespace osl
{
  namespace search
  {
    class FixedEval
    {
      int draw_value;
    protected:
      ~FixedEval() {}
    public:
      FixedEval() : draw_value(0)
      {
      }
      void setDrawValue(int value) 
      {
	draw_value = value;
      }
      int drawValue() const { return draw_value; }
      /**
       * 詰による勝
       */
      static int winByCheckmate(Player P)
      {
	return eval::convert(P, EvalTraits<BLACK>::CHECKMATE_WIN);
      }
      /**
       * 駒得するループまたは相手の王手千日手
       */
      static int winByLoop(Player P) 
      {
	return eval::convert(P, EvalTraits<BLACK>::CHECKMATE_WIN-2);
      }
      /**
       * 末端で詰めろがかかっている場合のペナルティ.
       * P に詰めろがかかっている場合に threatmatePenalty(P)を足す
       */
      static int threatmatePenalty(Player P)
      {
	return winByCheckmate(alt(P))/2;
      }
      /**
       * 探索windowの下限 (負けでも更新される値)
       */
      static int minusInfty(Player P)
      {
	return -eval::convert(P, EvalTraits<BLACK>::CHECKMATE_WIN+2);
      }
      /**
       * 勝かどうか. loop勝も含める
       */
      static int isWinValue(Player P, int val) 
      {
	return eval::notLessThan(P, val, winByLoop(P));
      }
      /**
       * この値を越えれば勝. (奇数). loop勝も含める
       */
      static int winThreshold(Player P) 
      {
	return eval::convert(P, EvalTraits<BLACK>::CHECKMATE_WIN-3);
      }
      /**
       * 探索して意味がある範囲 (偶数)
       */
      static int windowMax(Player P) 
      {
	return winByLoop(P);
      }
    };
    template <class EvalT>
    struct SearchEvalBase : public FixedEval
    {
      typedef EvalT eval_t;

    protected:
      SearchEvalBase() {
	assert(winThreshold(BLACK) > eval_t::infty());
      }
      ~SearchEvalBase() {}
    };
  } // namespace search
} // namespace osl

#endif /* _SEARCHEVALBASE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
