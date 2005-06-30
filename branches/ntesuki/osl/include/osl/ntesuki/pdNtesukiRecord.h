#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiMoveList.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/misc/carray.h"
#include "osl/state/hashEffectState.h"
#include "osl/container/moveVector.h"
#include "osl/pathEncoding.h"
#include <iostream>

namespace osl
{
  namespace ntesuki
  {

    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class PdNtesukiRecord
    {
    public:
      static const unsigned int SIZE = 2;

      /* ----------------------------------------------------------------------
       * Visit Lock 関係開始
       * ----------------------------------------------------------------------
       */
      class VisitLock
      {
	PdNtesukiRecord* record;
      public:
	VisitLock(PdNtesukiRecord* record)
	  : record(record)
	{
	  ntesuki_assert(!record->isVisited());
	  record->setVisited();
	}
	~VisitLock()
	{
	  ntesuki_assert(record->isVisited());
	  record->resetVisited();
	}
      };

      class UnVisitLock
      {
	PdNtesukiRecord* record;
      public:
	UnVisitLock(PdNtesukiRecord* record)
	  : record(record)
	{
	  ntesuki_assert(record->isVisited());
	  record->resetVisited();
	}
	~UnVisitLock()
	{
	  ntesuki_assert(!record->isVisited());
	  record->setVisited();
	}
      };

      /* ----------------------------------------------------------------------
       * Visit Lock 関係終
       * ----------------------------------------------------------------------
       */
    private:
      typedef CArray<PdNtesukiResult, SIZE> values_t;
      typedef CArray<NtesukiMove *, SIZE> moves_t;
      values_t values_black, values_white;
      moves_t best_move;

      bool visited;
      bool by_simulation;
      PdNtesukiRecord();


      template <Player P> values_t& values()
      {
	if (P == BLACK)
	  return values_black;
	else
	  return values_white;
      }

      template <Player P> const values_t& values() const
      {
	if (P == BLACK)
	  return values_black;
	else
	  return values_white;
      }

    public:
      /** root からの最短パスの距離 */
      unsigned short distance;
      HashKey key;
      NtesukiMoveList moves;

      PdNtesukiRecord(signed short distance,
		      const HashKey& key);

      /**
       * 探索の結果を格納する
       * @param m 
       */
      template <Player P> void
      setResult(int i,
		const PdNtesukiResult& r,
		NtesukiMove *m,
		bool by_simulation)
      {
	values<P>()[i] = r;
	
	if (m)
	  {
	    assert(r.isFinal());
	    assert(!best_move[i]);
	    best_move[i] = m;
	  }

	if (by_simulation)
	  {
	    assert(r.isFinal());
	    by_simulation = by_simulation;
	  }
      }

      /**
       * このノードの PdNtesukiResult の値を調べる
       */
      template <Player P> const PdNtesukiResult
      getValue(int i) const
      {
	return  values<P>()[i];
      }

      const PdNtesukiResult
      getValueSlow(Player player, int i) const
      {
	if (BLACK == player)
	  return  values<BLACK>()[i];
	else
	  return  values<WHITE>()[i];
      }

      bool isVisited() const { return visited; }

      void setVisited()
      {
	check_assert (!visited);
	visited = true;
      }

      void resetVisited()
      {
	check_assert (visited);
	visited = false;
      }

      bool needMoveGeneration() const
      {
	return moves.empty();
      }

      const NtesukiMove* getBestMove(int i) const
      {
	return best_move[i];
      }

      NtesukiMove* getBestMove(int i)
      {
	return best_move[i];
      }

      template <osl::Player P> void
      setUpAttackNode(const NumEffectState& state,
		      NtesukiAttackMoveGenerator *gam,
		      int pass_left);

      template <Player P> void
      setUpDefenseNode(const NumEffectState& state,
		       NtesukiDefenseMoveGenerator *gdm,
		       bool under_attack,
		       const Position& last_to);
    };
    std::ostream& operator<<(std::ostream&, const osl::ntesuki::PdNtesukiRecord&);

  }//ntesuki
}//osl

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
