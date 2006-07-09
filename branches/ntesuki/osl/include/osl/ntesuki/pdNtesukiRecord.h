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
#include "enhancements.h"
#include <iosfwd>

namespace osl
{
  namespace ntesuki
  {
    class PdNtesukiRecord;
    class RecordList;
    class PathEncodingList : public slist<PathEncoding>
    {
    };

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
      static const unsigned int SIZE = NTESUKI_LIMIT;
      enum IWScheme { no_iw = 0,
		      strict_iw = 1,
		      pn_iw = 2 };

      enum PSScheme { no_ps = 0,
		      pn_ps = 1 };

      enum ISScheme { no_is = 0,
		      tonshi_is = 1,
		      delay_is = 2,
		      normal_is = 3 };

      static unsigned int fixed_search_depth;
      static unsigned int inversion_cost;
      static bool use_dominance;

      /* Visit Lock
       */
      class VisitLock;
      class UnVisitLock;

      /** 各プレイヤの持駒 */
      PieceStand black_stand, white_stand;

      /** root からの最短 path の距離
       */
      unsigned short distance;

      /** 局面の HashKey */
      HashKey key;

      /** 盤面・手番が同じで，持駒だけ違う局面のリスト */
      RecordList *same_board_list;

      /** この局面の手 */
      NtesukiMoveList moves;

      /**
       * コンストラクタ.
       */
      PdNtesukiRecord(signed short distance,
		      const HashKey& key,
		      const PieceStand& white_stand,
		      RecordList* same_board_list);

      /** 手番 */
      const Player turn() const
      {
	return key.turn();
      }

      /**
       * この局面での各プレイヤの持駒.
       */
      template<Player P> const PieceStand&
      getPieceStand() const
      {
	return piece_stand<P>();
      }

      /**
       * シミュレーションで使う手.
       * dominance で証明された局面の moves は空なので，
       * dominator の moves を使う.
       */
      template<Player P> const NtesukiMoveList&
      movesForSimulation(int pass_left) const;

      /**
       * 証明駒を計算する.
       */
      template <Player P>
      PieceStand
      calcProofPiecesOr(int pass_left,
			const NtesukiMove *m,
			const NumEffectState* state);

      template <Player P>
      PieceStand
      calcProofPiecesAnd(int pass_left,
			 const NumEffectState* state);
      
      /**
       * 証明駒を設定する.
       */
      template <Player P>
      void
      setProofPieces(int pass_left,
		     const PdNtesukiResult& r,
		     const NtesukiMove *m,
		     const PdNtesukiRecord* d,
		     const PieceStand* ps,
		     const NumEffectState* state);
      /**
       * 反証駒を設定する.
       */
      template <osl::Player P>
      void
      setDisproofPieces(int pass_left,
			const PdNtesukiResult& r,
			const NtesukiMove *m,
			const PdNtesukiRecord* d,
			const PieceStand* ps,
			const NumEffectState* state);
      /**
       * 探索の結果を格納する
       */
      template <Player P> void
      setResult(int i,
		const PdNtesukiResult& r,
		const NtesukiMove *m,
		const PdNtesukiRecord* d,
		bool bs,
		const PieceStand* ps = NULL,
		const NumEffectState* state = NULL);

      /** このノードの PdNtesukiResult の値を調べる */
      template <Player P> const PdNtesukiResult getValue(int i) const;
      template <Player P> const PdNtesukiResult getValueWithPath(int i, const PathEncoding path) const;
      template <Player P> const PdNtesukiResult getValueOr(int i, const PathEncoding path, IWScheme iwscheme) const;
      template <Player P> const PdNtesukiResult getValueAnd(int i, const PathEncoding path, IWScheme iwscheme, bool dual_lambda) const;
      const PdNtesukiResult getValueSlow(const Player player, int i) const;
      const PdNtesukiResult getValueOfTurn(int i) const;
      const PdNtesukiResult valueBeforeFinal() const;

      /**
       * 登録されてる最善手を返す.
       */
      template <Player P> const NtesukiMove* getBestMove(int i) const;
      const NtesukiMove* getBestMoveSlow(Player P, int i) const;

      /**
       * Loop になっているかチェック.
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
       * Fixed Depth Searcher によって値が設定されたか.
       */
      template <Player P> bool isByFixed() const;
      bool isByFixedSlow(Player P) const;
      
      /**
       * Dominance によって決まったノードだったら，その Dominate しているノード.
       */
      template <Player P> const PdNtesukiRecord* getDominator(int i) const;
      const PdNtesukiRecord* getDominatorSlow(Player P, int i) const;

      /**
       * このノードが n手すきになっているか.
       */
      template <Player> bool isNtesuki(int pass_left) const;
      template <Player> void setNtesuki(int pass_left);

      /**
       * このノードで親から来た oracle を試したか
       */
      template <Player> bool hasTriedPropagatedOracle(int pass_left) const;
      template <Player> void triedPropagatedOracle(int pass_left);

      /**
       * 証明駒を得る
       */
      template <Player P> PieceStand getPDPieces(int pass_left) const;
      PieceStand getPDPiecesSlow(Player p, int pass_left) const;
      template <Player P> void setPDPieces(int pass_left, const PieceStand p);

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
       * この path で loop になるか．
       */
      template <Player P> bool
      isLoopWithPath(int pass_left,
		     const PathEncoding& path) const;

      template <Player P> void
      setLoopWithPath(int pass_left,
		      const PathEncoding& path);

      template <Player P> bool
      hasLoop(int pass_left) const
      {
	return !loop_path_list<P>()[pass_left].empty();
      }

      /**
       * 最初に訪ずれたとき，手生成等を行う.
       */
      template <Player P>
      bool needMoveGeneration() const
      {
	return moves.empty();
      }

      template <Player P> void
      setUpNode(NumEffectState& state,
		NtesukiMoveGenerator *mg,
		bool generate_move = true,
		const Move last_move = Move::INVALID());


      bool operator==(const PdNtesukiRecord& record)
      {
	return key == record.key;
      }
      
    private:
      typedef CArray<PdNtesukiResult, SIZE> values_t;
      typedef CArray<const NtesukiMove *, SIZE> moves_t;
      typedef CArray<const PdNtesukiRecord *, SIZE> records_t;
      typedef CArray<short, SIZE - 1> nodesread_t;
      typedef CArray<PieceStand, SIZE> pdpieces_t;
      typedef CArray<bool, SIZE> flags_t;
      typedef CArray<PathEncodingList, SIZE> pell_t;
      values_t values_black, values_white;
      moves_t best_move_black, best_move_white;
      records_t dominator_black, dominator_white;
      pdpieces_t pd_pieces_black, pd_pieces_white;
      /** 同一の局面で，Loop になっているものの Path */
      pell_t loop_path_list_black, loop_path_list_white;


      PdNtesukiResult value_before_final;/** setResult で final な値を設定される直前の result  */

      bool visited;
      bool by_simulation;
      bool by_fixed_black, by_fixed_white;
      CArray<bool, SIZE> read_interpose;
      CArray<bool, SIZE> read_check_defense;
      flags_t is_ntesuki_black, is_ntesuki_white;
      flags_t propagated_oracle_black, propagated_oracle_white;
      
      PdNtesukiRecord();

      template <Player P> bool& by_fixed()
      {
	if (P == BLACK)
	  return by_fixed_black;
	else
	  return by_fixed_white;
      }

      template <Player P> const bool& by_fixed() const
      {
	if (P == BLACK)
	  return by_fixed_black;
	else
	  return by_fixed_white;
      }

      template <Player P> PieceStand& piece_stand()
      {
	if (P == BLACK)
	  return black_stand;
	else
	  return white_stand;
      }

      template <Player P> const PieceStand& piece_stand() const
      {
	if (P == BLACK)
	  return black_stand;
	else
	  return white_stand;
      }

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

      template <Player P> flags_t& is_ntesuki()
      {
	if (P == BLACK)
	  return is_ntesuki_black;
	else
	  return is_ntesuki_white;
      }

      template <Player P> const flags_t& is_ntesuki() const
      {
	if (P == BLACK)
	  return is_ntesuki_black;
	else
	  return is_ntesuki_white;
      }

      template <Player P> flags_t& propagated_oracle()
      {
	if (P == BLACK)
	  return propagated_oracle_black;
	else
	  return propagated_oracle_white;
      }

      template <Player P> const flags_t propagated_oracle() const
      {
	if (P == BLACK)
	  return propagated_oracle_black;
	else
	  return propagated_oracle_white;
      }

      template <Player P> pell_t& loop_path_list()
      {
	if (P == BLACK)
	  return loop_path_list_black;
	else
	  return loop_path_list_white;
      }

      template <Player P> const pell_t& loop_path_list() const
      {
	if (P == BLACK)
	  return loop_path_list_black;
	else
	  return loop_path_list_white;
      }

      template <Player P> void
      setFinal(int i,
	       const PdNtesukiResult& r,
	       const NtesukiMove *m,
	       const PdNtesukiRecord* d,
	       const PieceStand* ps,
	       const NumEffectState* state);

      /**
       * Dominace の伝播用.
       */
      void lookup_same_board_list();

      template <Player P>
      void propagate_proof(int pass_left);

      template <Player P>
      void propagate_disproof(int pass_left);

      template <Player P>
      bool isDominatedByProofPieces(PdNtesukiRecord* record,
				 int pass_left);

      template <Player P>
      bool isDominatedByDisproofPieces(PdNtesukiRecord* record,
				       int pass_left);

      template <Player P>
      bool isBetterFor(PdNtesukiRecord* record);
    };
    std::ostream& operator<<(std::ostream&, const osl::ntesuki::PdNtesukiRecord&);

    std::ostream& operator<<(std::ostream&,
			     const osl::ntesuki::PdNtesukiRecord::IWScheme&);
    std::istream& operator>>(std::istream&,
			     osl::ntesuki::PdNtesukiRecord::IWScheme&);

    std::ostream& operator<<(std::ostream&,
			     const osl::ntesuki::PdNtesukiRecord::PSScheme&);
    std::istream& operator>>(std::istream&,
			     osl::ntesuki::PdNtesukiRecord::PSScheme&);

    std::ostream& operator<<(std::ostream&,
			     const osl::ntesuki::PdNtesukiRecord::ISScheme&);
    std::istream& operator>>(std::istream&,
			     osl::ntesuki::PdNtesukiRecord::ISScheme&);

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
