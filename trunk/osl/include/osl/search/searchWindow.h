/* searchWindow.h
 */
#ifndef _SEARCHWINDOW_H
#define _SEARCHWINDOW_H

#include "osl/search/simpleHashRecord.h"
namespace osl
{
  namespace search
  {
    struct AlphaBetaWindow
    {
      int alphaValue, betaValue;
      explicit AlphaBetaWindow(int a, int b) : alphaValue(a), betaValue(b)
      {
      }
      int& alpha() { return alphaValue; }
      int& beta()  { return betaValue; }
      int alpha() const { return alphaValue; }
      int beta()  const { return betaValue; }
      AlphaBetaWindow flipPlayer() const
      {
	return AlphaBetaWindow(beta(), alpha());
      }
    };

    template <Player P, class EvalBase>
    struct AlphaBetaWindowUtil
    {
      typedef typename EvalBase::eval_t eval_t;
      /**
       * NullWindow の場合と違って window を狭く出来ることがある．
       */
      template <class Recorder>
      static
      bool isOutOfWindow(const SimpleHashRecord& record, int limit, 
			 AlphaBetaWindow& w, int& val,
			 const Recorder& recorder) 
      {
	int tableVal;
	if (record.template hasGreaterLowerBound<P>(limit, w.alpha(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  w.alpha() = tableVal;
	  if (EvalTraits<P>::notLessThan(tableVal, w.beta()))
	  {
	    recorder.tableHitLowerBound(P, tableVal, w.beta(), limit);
	    val = tableVal;
	    return true;
	  }
	} 
	if (record.template hasLesserUpperBound<P>(limit, w.beta(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  w.beta() = tableVal;
	  if (EvalTraits<P>::notLessThan(w.alpha(), tableVal))
	  {
	    recorder.tableHitUpperBound(P, tableVal, w.alpha(), limit);
	    val = tableVal;
	    return true;
	  }
	}
	return false;
      }
    };
    

    struct NullWindow
    {
      int value;

      explicit NullWindow(int v) :value(v)
      {
      }
      int& alpha() { return value; }
      int& beta()  { return value; }
      int alpha() const { return value; }
      int beta()  const { return value; }
    };

    template <Player P, class EvalBase, bool bestMoveExtension=false>
    struct NullWindowUtil
    {
      typedef typename EvalBase::eval_t eval_t;
      /** 
       * Record と比べて cut できるかどうかを判定する.
       * @return cut できるかどうか
       * @param val cut 出来る場合は upper/lower bound が入る
       * @param bestMoveExtension 真の場合 window を越えていても
       *   詰でないと cut しない．一度同じ深さで探索した手を，
       *   これから読む手の確率を高くとることで延長する時に使用するため
       */
      template <class Recorder>
      static
      bool isOutOfWindow(const SimpleHashRecord& record, int limit, 
			 NullWindow w,
			 int& val, const Recorder& recorder)
      {
	int tableVal;
	if (record.template hasGreaterLowerBound<P>(limit, w.beta(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  recorder.tableHitLowerBound(P, tableVal, w.beta(), limit);
	  if ((! bestMoveExtension)
	      || EvalBase::isWinValue(P, tableVal))
	  {
	    val = tableVal;
	    return true;
	  }
	} 
	if (record.template hasLesserUpperBound<P>(limit, w.alpha(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  recorder.tableHitUpperBound(P, tableVal, w.alpha(), limit);
	  if ((! bestMoveExtension)
	      || EvalBase::isWinValue(alt(P), tableVal))
	  {
	    val = tableVal;
	    return true;
	  }
	}
	return false;
      }

    };
    
  } // namespace search
} // namespace osl


#endif /* _SEARCHWINDOW_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
