/* evalTraits.h
 */
#ifndef _EVAL_TRAITS_H
#define _EVAL_TRAITS_H

#include "osl/player.h"
#include <algorithm>
namespace osl{
  template<Player P>
  struct EvalTraits;

  /**
     取り合い解析で玉が巻き込まれると pieceEval で 45300 にはなる可能性がある
   */
  template<>
  struct EvalTraits<BLACK>{
    static const int delta=1;
    static const int minusInfty=-45300;
    static inline int max(int v1,int v2){ return std::max(v1,v2); }
    static inline int min(int v1,int v2){ return std::min(v1,v2); }
  };

  template<>
  struct EvalTraits<WHITE>{
    static const int delta=-1;
    static const int minusInfty=45300;
    static inline int max(int v1,int v2){ return std::min(v1,v2); }
    static inline int min(int v1,int v2){ return std::max(v1,v2); }
  };

  template<Player P>
  bool betterThan(int v1,int v2);

  template<>
  inline bool betterThan<BLACK>(int v1,int v2){
    return v1>v2;
  }

  template<>
  inline bool betterThan<WHITE>(int v1,int v2){
    return v1<v2;
  }

  inline bool betterThan(Player p, int v1,int v2)
  {
    if (p == BLACK)
      return betterThan<BLACK>(v1,v2);
    else
      return betterThan<WHITE>(v1,v2);
  }

  inline bool isEvalValueConsistent(int v)
  {
    return betterThan<BLACK>(v, EvalTraits<BLACK>::minusInfty)
      && betterThan<WHITE>(v, EvalTraits<WHITE>::minusInfty);
  }
  
} // namespace osl

#endif /* _EVAL_TRAITS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
