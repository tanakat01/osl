/* interposeSimulation.h
 */
#ifndef _INTERPOSESIMULATION_H
#define _INTERPOSESIMULATION_H

#include "osl/player.h"
namespace osl
{
  class PathEncoding;
  namespace checkmate
  {
    class CheckHashRecord;
    class CheckMove;
    /**
     * @param P 攻撃側
     */
    template <Player P>
    struct InterposeSimulation
    {
      /** 現在の局面と record で 中合の move を指した時に
       * 兄弟ノードから oracle を探してシミュレーションする 
       */
      template<class State, class Table>
      static bool proof(State& state, PathEncoding& path,
			const CheckHashRecord *record, Table& table,
			const CheckMove& move);
      /** 
       * oracle で詰んだ時に，getTo(oracle.move) が同じ兄弟が
       * 詰むかどうかをシミュレーションする．
       */
      template<class State, class Table>
      static void proofSibling(State& state, PathEncoding& path,
			       CheckHashRecord *record, Table& table,
			       const CheckMove& oracle);
    private:
      /**
       * target を指した後，guide と同様につむかどうかを確かめる
       */
      template<class State, class Table>
      static bool proof(State& state, PathEncoding& path, Table& table, 
			const CheckMove& target, const CheckHashRecord *guide);

    };
  } // namespace checkmate
} // namespace osl

#endif /* _INTERPOSESIMULATION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
