/* defenseSimulation.h
 */
#ifndef _DEFENSE_SIMULATION_H
#define _DEFENSE_SIMULATION_H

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
    struct DefenseSimulation
    {
      /** 
       * oracle で反証された時に，drop で oracle.move.ptype() が同じ兄弟が
       * 反証できるかどうかをシミュレーションする．
       */
      template<class State, class Table>
      static void disproofDropSibling(State& state, PathEncoding& path,
				      CheckHashRecord *record, Table& table,
				      const CheckMove& oracle,
				      size_t& node_count);
      /**
       * NoPromote 用:
       * target を指した後，guide と同様に反証できるかどうかを確かめる
       */
      template<class State, class Table>
      static bool disproofNoPromote(State& state, PathEncoding& path, 
				    CheckHashRecord *record, Table& table, 
				    CheckMove& target, 
				    const CheckMove& guide, size_t& node_count);
    private:
      /**
       * target を指した後，guide と同様に反証できるかどうかを確かめる
       */
      template<class State, class Table>
      static bool disproof(State& state, PathEncoding& path, Table& table, 
			   const CheckMove& target, 
			   CheckHashRecord *guide, size_t& node_count);

    };
  } // namespace checkmate
} // namespace osl

#endif /* _DEFENSE_SIMULATION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
