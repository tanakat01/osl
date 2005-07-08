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
    class PdNtesukiRecord;
    class RecordList;

    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class PdNtesukiRecord
    {
    public:
      /**
       * 各配列のサイズ. SIZE - 1 手すきまで調べられる.
       */
      static const unsigned int SIZE = 2;

      /**
       * この Record に関してどの程度 simulation が済んでいるかを
       * 格納するためのクラス.
       */
      class Age
      {
	unsigned int val;
      public:
	Age() : val(0) {}

	unsigned int getAttackBackSuccess() const { return val & 0xffff; }
	void incAttackBackSuccess() { val += 1; ntesuki_assert(val < 0xffff); }
	unsigned int getAttackBackFail() const { return (val >> 16) & 0xffff; }
	void incAttackBackFail() { val += (1 << 16); ntesuki_assert(val < 0xffff); }
      };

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
      typedef CArray<const PdNtesukiRecord *, SIZE> records_t;
      values_t values_black, values_white;
      moves_t best_move_black, best_move_white;
      records_t dominator_black, dominator_white;
      NtesukiMoveList moves_black, moves_white;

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

      template <Player P> moves_t& best_move()
      {
	if (P == BLACK)
	  return best_move_black;
	else
	  return best_move_white;
      }

      template <Player P> const moves_t& best_move() const
      {
	if (P == BLACK)
	  return best_move_black;
	else
	  return best_move_white;
      }

      template <Player P> records_t& dominator()
      {
	if (P == BLACK)
	  return dominator_black;
	else
	  return dominator_white;
      }

      template <Player P> const records_t& dominator() const
      {
	if (P == BLACK)
	  return dominator_black;
	else
	  return dominator_white;
      }

      void lookup_same_board_list();
      template <Player P>
      bool isBetterFor(PdNtesukiRecord* record);
    public:
      /** root からの最短パスの距離 */
      unsigned short distance;
      HashKey key;
      RecordList *same_board_list;
      Age age;

      /**
       * コンストラクタ.
       */
      PdNtesukiRecord(signed short distance,
		      const HashKey& key,
		      RecordList* same_board_list);


      const Player turn() const
      {
	return key.turn();
      }

      /**
       * この局面の手を返す
       */
      template<Player P>
      NtesukiMoveList&
      moves()
      {
	if (P == BLACK)
	  return moves_black;
	else
	  return moves_white;
      }

      template<Player P>
      const NtesukiMoveList&
      moves() const
      {
	if (P == BLACK)
	  return moves_black;
	else
	  return moves_white;
      }

      const NtesukiMoveList&
      movesSlow(Player P) const
      {
	if (P == BLACK)
	  return moves_black;
	else
	  return moves_white;
      }

      template<Player P>
      const NtesukiMoveList&
      movesForSimulation(int pass_left) const
      {
	const PdNtesukiRecord* have_dominator = dominator<P>()[pass_left];
	if (have_dominator)
	{
	  return have_dominator->moves<P>();
	}
	else
	{
	  if (P == BLACK)
	    return moves_black;
	  else
	    return moves_white;
	}
      }

      /**
       * 探索の結果を格納する
       * @param m 
       */
      template <Player P> void
      setResult(int i,
		const PdNtesukiResult& r,
		NtesukiMove *m,
		const PdNtesukiRecord* d,
		bool bs)
      {
	ntesuki_assert(!values<P>()[i].isFinal());
	ntesuki_assert(!best_move<P>()[i]);

	values<P>()[i] = r;

	best_move<P>()[i] = m;
	dominator<P>()[i] = d;
	by_simulation = bs;
#ifndef NDEBUG
	if (by_simulation)
	{
	  ntesuki_assert(r.isFinal());
	}

	if (m)
	{
	  ntesuki_assert(r.isFinal());
	  ntesuki_assert(m->getRecord());
	  if (m->isAttackBack())
	  {
	    ntesuki_assert(r == ProofDisproof::AttackBack());
	  }
	}

	if (key.turn() == P)//attaker's turn
	{
	  if (values<P>()[i].isCheckmateSuccess())
	  {
	    ntesuki_assert(m);
	  }
	}
	else//defender's turn
	{
	  if (values<P>()[i].isCheckmateFail())
	  {
	    ntesuki_assert(m);
	  }
	}
#endif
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
      getValueSlow(const Player player, int i) const
      {
	if (BLACK == player)
	  return  values<BLACK>()[i];
	else
	  return  values<WHITE>()[i];
      }

      const PdNtesukiResult
      getValueOfTurn(int i) const
      {
	return getValueSlow(turn(), i);
      }

      bool isVisited() const { return visited; }

      void setVisited()
      {
	ntesuki_assert (!visited);
	visited = true;
      }

      void resetVisited()
      {
	ntesuki_assert (visited);
	visited = false;
      }

      template <Player P>
      bool needMoveGeneration() const
      {
	return moves<P>().empty();
      }

      template <Player P>
      const NtesukiMove* getBestMove(int i) const
      {
	return best_move<P>()[i];
      }

      const NtesukiMove* getBestMoveSlow(Player P, int i) const
      {
	if (BLACK == P)
	  return getBestMove<BLACK>(i);
	else
	  return getBestMove<WHITE>(i);
      }

      template <Player P>
      NtesukiMove* getBestMove(int i)
      {
	return best_move<P>()[i];
      }

      NtesukiMove* getBestMoveSlow(Player P, int i)
      {
	if (BLACK == P)
	  return getBestMove<BLACK>(i);
	else
	  return getBestMove<WHITE>(i);
      }

      template <Player P>
      const PdNtesukiRecord* getDominator(int i) const
      {
	return dominator<P>()[i];
      }

      const PdNtesukiRecord* getDominatorSlow(Player P, int i) const
      {
	if (P == BLACK)
	  return getDominator<BLACK>(i);
	else
	  return getDominator<WHITE>(i);
      }

      template <osl::Player P> void
      setUpAttackNode(const NumEffectState& state,
		      NtesukiAttackMoveGenerator *gam,
		      int pass_left,
		      bool generate_move = true);

      template <Player P> void
      setUpDefenseNode(const NumEffectState& state,
		       NtesukiDefenseMoveGenerator *gdm,
		       bool under_attack,
		       const Position& last_to);
    };
    std::ostream& operator<<(std::ostream&, const osl::ntesuki::PdNtesukiRecord&);

    /**
     * PdNtesukiRecord のリスト.
     * - PdNtesukiTable で同じ局面を持つ
     */
    class RecordList : public slist<PdNtesukiRecord>
    {
    };
  }//ntesuki
}//osl

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
