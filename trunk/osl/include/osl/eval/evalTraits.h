/* evalTraits.h
 */
#ifndef _EVAL_TRAITS_H
#define _EVAL_TRAITS_H

#include "osl/player.h"
#include <algorithm>
namespace osl
{
  namespace eval
  {
    template<Player P>
    struct EvalTraits;

    template<>
    struct EvalTraits<BLACK>
    {
      static const int delta=1;
      // minusInfty become specific to Evaluation class
      static int max(int v1,int v2){ return std::max(v1,v2); }
      static int min(int v1,int v2){ return std::min(v1,v2); }

      static bool betterThan(int v1,int v2) 
      {
	return v1 > v2;
      }
      static bool notLessThan(int v1,int v2) {
	return v1 >= v2;
      }
    };

    template<>
    struct EvalTraits<WHITE>
    {
      static const int delta=-1;
      static int max(int v1,int v2){ return std::min(v1,v2); }
      static int min(int v1,int v2){ return std::max(v1,v2); }

      static bool betterThan(int v1,int v2) 
      {
	return v1 < v2;
      }
      static bool notLessThan(int v1,int v2) 
      {
	return v1 <= v2;
      }
    };

    inline bool betterThan(Player p, int v1,int v2)
    {
      assert(isValid(p));
      if (p == BLACK)
	return EvalTraits<BLACK>::betterThan(v1,v2);
      else
	return EvalTraits<WHITE>::betterThan(v1,v2);
    }
    inline bool notLessThan(Player p, int v1,int v2)
    {
      assert(isValid(p));
      if (p == BLACK)
	return EvalTraits<BLACK>::notLessThan(v1,v2);
      else
	return EvalTraits<WHITE>::notLessThan(v1,v2);
    }

    inline int max(Player p, int v1, int v2)
    {
      assert(isValid(p));
      if (p == BLACK)
	return EvalTraits<BLACK>::max(v1,v2);
      else
	return EvalTraits<WHITE>::max(v1,v2);
    }

    /**
     * playerにとってちょっと高い値
     */
    inline int delta(Player p)
    {
      assert(isValid(p));
      if (p == BLACK)
	return EvalTraits<BLACK>::delta;
      else
	return EvalTraits<WHITE>::delta;
    }

    template <class Eval>
    inline bool isConsistentValue(int value)
    {
      return ((value % 2) == 0)
	&& EvalTraits<BLACK>::betterThan(value, Eval::template minusInfty<BLACK>())
	&& EvalTraits<WHITE>::betterThan(value, Eval::template minusInfty<WHITE>());
    }
  } // namespace eval
  using eval::EvalTraits;
} // namespace osl

#endif /* _EVAL_TRAITS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
