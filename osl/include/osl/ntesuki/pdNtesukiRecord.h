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

#define USE_DOMINANCE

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

      /* Visit Lock
       */
      class VisitLock;
      class UnVisitLock;

    private:
      typedef CArray<PdNtesukiResult, SIZE> values_t;
      typedef CArray<const NtesukiMove *, SIZE> moves_t;
      typedef CArray<const PdNtesukiRecord *, SIZE> records_t;
      typedef CArray<char, SIZE> isntesuki_t;
      typedef CArray<short, SIZE - 1> nodesread_t;
      typedef CArray<PieceStand, SIZE> pdpieces_t;
      values_t values_black, values_white;
      moves_t best_move_black, best_move_white;
      records_t dominator_black, dominator_white;
      isntesuki_t isntesuki_black, isntesuki_white;
      nodesread_t nodesread_black,  nodesread_white;
      pdpieces_t pd_pieces_black, pd_pieces_white;

      PdNtesukiResult value_before_final;/** setResult で final な値を設定される直前の result  */
      PdNtesukiRecord *after_pass;/** この局面からパスをしたときに得られる局面のレコード */

      bool visited;
      bool by_simulation;
      CArray<bool, SIZE> read_interpose;
      CArray<bool, SIZE> read_check_defense;
      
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

      template <Player P> isntesuki_t& isntesuki()
      {
	if (P == BLACK)
	  return isntesuki_black;
	else
	  return isntesuki_white;
      }

      template <Player P> const isntesuki_t& isntesuki() const
      {
	if (P == BLACK)
	  return isntesuki_black;
	else
	  return isntesuki_white;
      }

      template <Player P> nodesread_t& nodesread()
      {
	if (P == BLACK)
	  return nodesread_black;
	else
	  return nodesread_white;
      }

      template <Player P> const nodesread_t& nodesread() const
      {
	if (P == BLACK)
	  return nodesread_black;
	else
	  return nodesread_white;
      }

      template <Player P> pdpieces_t& pdpieces()
      {
	if (P == BLACK)
	  return pd_pieces_black;
	else
	  return pd_pieces_white;
      }

      template <Player P> const pdpieces_t& pdpieces() const
      {
	if (P == BLACK)
	  return pd_pieces_black;
	else
	  return pd_pieces_white;
      }


      template <Player P> void
      setFinal(int i,
	       const PdNtesukiResult& r,
	       const NtesukiMove *m,
	       const PdNtesukiRecord* d,
	       const PieceStand* ps = NULL);

      /**
       * Dominace の伝播用.
       */
      void lookup_same_board_list();

      template <Player P>
      void propagate_proof(int pass_left);

      template <Player P>
      void propagate_disproof(int pass_left);

      template <Player P>
      bool isBetterFor(PdNtesukiRecord* record);
    public:
      /** root からの最短 path の距離 */
      unsigned short distance;
      HashKey key;
      RecordList *same_board_list;
      NtesukiMoveList moves;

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

      template<Player P>
      const NtesukiMoveList&
      movesForSimulation(int pass_left) const
      {
	const PdNtesukiRecord* have_dominator = dominator<P>()[pass_left];
	if (have_dominator)
	{
	  return have_dominator->moves;
	}
	else
	{
	  return moves;
	}
      }

      /**
       * 探索の結果を格納する
       * @param m 
       */
      template <Player P> void
      setResult(int i,
		const PdNtesukiResult& r,
		const NtesukiMove *m,
		const PdNtesukiRecord* d,
		bool bs,
		const PieceStand* ps = NULL);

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

      const PdNtesukiResult valueBeforeFinal() const
      {
	return value_before_final;
      }

      /**
       * PASS の後のノードの Record を返す.
       */
      PdNtesukiRecord *getPass()
      {
	return after_pass;
      }

      const PdNtesukiRecord *getPass() const
      {
	return after_pass;
      }

      void setPass(PdNtesukiRecord *record)
      {
	assert(NULL == after_pass);
	after_pass = record;
      }

      /**
       * 登録されてる最善手を返す
       */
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

      /**
       * Loop になっているかチェック
       */
      bool isVisited() const { return visited; }

      void setVisited()
      {
	assert (!visited);
	visited = true;
      }

      void resetVisited()
      {
	assert (visited);
	visited = false;
      }

      /**
       * Dominance によって決まったノードだったら，その Dominate しているノード.
       */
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

      /**
       * NTESUKI であるかをどこまで確認したか.
       */
      template <osl::Player P>
      bool shouldRead(int i, PdNtesukiRecord *parent)
      {
	if (isntesuki<P>()[i] == -1)
	{
	  return true;
	}
	else if (isntesuki<P>()[i] < parent->isntesuki<P>()[i])
	{
	  isntesuki<P>()[i] = parent->isntesuki<P>()[i];
	  return true;
	}
	return false;
      }
      
      template <osl::Player P>
      int getNtesukiReadLimit(int i)
      {
	return 1 << isntesuki<P>()[i];
      }

      template <osl::Player P>
      void nextNtesukiReadLimit(int i)
      {
	if (isntesuki<P>()[i] < 8)
	  isntesuki<P>()[i] += 1;
      }

      template <osl::Player P>
      void setNtesuki(int i)
      {
	assert(isntesuki<P>()[i] != -1);
	isntesuki<P>()[i] = -1;
      }

      template <osl::Player P>
      bool isNtesuki(int i) const
      {
	return isntesuki<P>()[i] == -1;
      }

      template <osl::Player P>
      int getNtesuki(int i) const
      {
	return isntesuki<P>()[i];
      }

      /**
       * LESS_NTESUKI を調べるために，どこまで読まれたか
       */
      template <Player P>
      const short
      getNodesRead(int pass_left) const
      {
	return nodesread<P>()[pass_left];
      }

      template <Player P>
      void
      setNodesRead(int pass_left, int n)
      {
	if (n > SHRT_MAX) n = SHRT_MAX;
	nodesread<P>()[pass_left] = n;
      }

      /**
       * 証明駒を得る
       */
      template <Player P>
      PieceStand getPDPieces(int pass_left) const
      {
	return pdpieces<P>()[pass_left];
      }

      PieceStand getPDPiecesSlow(Player p, int pass_left) const
      {
	if (p == BLACK)
	  return pdpieces<BLACK>()[pass_left];
	else
	  return pdpieces<WHITE>()[pass_left];
      }

      template <Player P>
      void
      setPDPieces(int pass_left, const PieceStand p)
      {
	pdpieces<P>()[pass_left] = p;
      }
      /**
       * 無駄合いを読むべきか.
       */
      bool readInterpose(int pass_left) const
      {
	return read_interpose[pass_left];
      }

      void setReadInterpose(int pass_left)
      {
	read_interpose[pass_left] = true;
      }

      /**
       * defense の際に王手を読むべきか.
       */
      bool readCheckDefense(int pass_left) const
      {
	return read_check_defense[pass_left];
      }

      void setReadCheckDefense(int pass_left)
      {
	read_check_defense[pass_left] = true;
      }

      /**
       * 最初に訪ずれたとき，手生成等を行う.
       */
      template <osl::Player P>
      bool needMoveGeneration() const
      {
	return moves.empty();
      }


      template <osl::Player P> void
      setUpAttackNode(NumEffectState& state,
		      NtesukiMoveGenerator *mg,
		      bool generate_move = true);

      template <Player P> void
      setUpDefenseNode(NumEffectState& state,
		       NtesukiMoveGenerator *mg);

      bool operator==(const PdNtesukiRecord& record)
      {
	return key == record.key;
      }
      
    };
    std::ostream& operator<<(std::ostream&, const osl::ntesuki::PdNtesukiRecord&);

    class PdNtesukiRecord::VisitLock
    {
      PdNtesukiRecord* record;
    public:
      VisitLock(PdNtesukiRecord* record)
	: record(record)
      {
	assert(!record->isVisited());
	record->setVisited();
      }
      ~VisitLock()
      {
	assert(record->isVisited());
	record->resetVisited();
      }
    };

    class PdNtesukiRecord::UnVisitLock
    {
      PdNtesukiRecord* record;
    public:
      UnVisitLock(PdNtesukiRecord* record)
	: record(record)
      {
	assert(record->isVisited());
	record->resetVisited();
      }
      ~UnVisitLock()
      {
	assert(!record->isVisited());
	record->setVisited();
      }
    };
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
