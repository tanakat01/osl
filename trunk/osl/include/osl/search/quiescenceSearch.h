/* quiescenceSearch.h
 */
#ifndef _QUIESCENCESEARCH_H
#define _QUIESCENCESEARCH_H

#include "osl/search/searchEvalBase.h"
#include "osl/search/searchWindow.h"
#include "osl/search/quiescenceRecord.h"
#include "osl/pieceEval.h"
#include "osl/pathEncoding.h"
namespace osl
{
  class MoveVector;
  class HashKey;
  namespace search
  {
    class SimpleHashTable;

    template <class State>
    struct NullCheckMater
    {
      template <Player P>
      bool isWinningStateByOracleLastMove(State&, PathEncoding, Move&, Move)
      {
	return false;
      }
    };

    /**
     * 取り合い探索の記録をとる.
     * init しない限り記録は残らない
     */
    struct QSearchLog
    {
      static void pushMove(int depth, Move m);
      static void node(int depth, int alpha, int beta, int result);
      static void init(const char *filename);
      static void close();
    };

    struct QSearchTraits
    {
      enum { MaxDepth = 6 };
    };

    /**
     * 取り合い探索 (静止探索).
     *
     * - 試すのは取る手と成る手のみ
     *
     * TODO:
     * - 将来は，逃げる手，有効王手も候補?
     *
     * @param State 現在は HashEffectState が標準
     */
    template <class State, class EvalT, class Checkmate=NullCheckMater<State> >
    class QuiescenceSearch : protected SearchEvalBase<EvalT>
    {
      typedef SearchEvalBase<EvalT> base_t;
      State& state;
      SimpleHashTable& table;
      Checkmate *checkmateSearcher;
      PathEncoding path;
      /**
       * 探索ノード数
       */
      int node_count;
    public:
      typedef typename base_t::eval_t eval_t;
      typedef typename State::effect_state_t effect_state_t;
      using base_t::isWinValue;
    
      QuiescenceSearch(State& s, SimpleHashTable& t, Checkmate *c=0)
	: state(s), table(t), checkmateSearcher(c), path(s.getTurn()),
	  node_count(0)
      {
      }
      QuiescenceSearch(const PathEncoding& p,
		       State& s, SimpleHashTable& t, Checkmate *c=0)
	: state(s), table(t), checkmateSearcher(c), path(p),
	  node_count(0)
      {
      }
      template <Player P>
      int search(eval_t ev, Move last_move)
      {
	assert(state.getTurn() == P);
	return search<P>(base_t::winValue(alt(P)), base_t::winValue(P), 
			       ev, last_move);
      }
      int search(Player P, eval_t ev, Move last_move)
      {
	if (P == BLACK)
	  return search<BLACK>(ev, last_move);
	else
	  return search<WHITE>(ev, last_move);
      }

      template <Player P>
      int search(NullWindow window, eval_t ev, Move last_move)
      {
	const int beta = EvalTraits<P>::min
	  (base_t::winValue(P), 
	   window.beta()+base_t::delta(P)
	   +eval_t::getCaptureVal(newPtypeO(alt(P),PAWN)));
	return search<P>(base_t::winValue(alt(P)), beta, ev, last_move);
      }
      template <Player P>
      int search(const AlphaBetaWindow& window, eval_t ev, Move last_move)
      {
	return search<P>(window.alpha(), window.beta(), ev, last_move);
      }
      template <Player P>
      int search(int alpha, int beta, eval_t ev, Move last_move)
      {
	return search<P>(alpha, beta, QSearchTraits::MaxDepth, ev, last_move);
      }
      template <Player P>
      int search(int alpha, int beta, int depth, eval_t ev, Move last_move);
    private:
      template <Player P, bool hasRecord> inline
      int searchMain(QuiescenceRecord *record, 
		     int alpha, int beta, int depth, eval_t ev, Move last_move);
      template <bool hasRecord, class TYPE> inline
      bool isRecorded(QuiescenceRecord *record, TYPE type)
      {
	return hasRecord && record->flags.isGenerated(type);
      }
      template <bool hasRecord, class TYPE> inline
      void recordGeneration(QuiescenceRecord *record, TYPE type, 
			    const MoveVector& moves);
      /**
       * PTYPE を取る手を生成して examineMoves を呼ぶ
       * @return cut できるか
       */
      template <Player P, Ptype PTYPE, bool hasRecord>
      bool examineCapture(QuiescenceRecord *record,
			  int& curVal, MoveVector& working, int& alpha, 
			  int beta, int depth, eval_t ev, Piece lastPiece);
      template <Player P>
      int staticValue(eval_t ev, int alpha);
    public:
      /**
       * @return cut できるか
       * @param exceptFor TakeBack で試した手を後から重複して試さないために使う.
       *   template parameter の checkExceptFor がtrue の時だけ見る
       */
      template <Player P, bool allowCut, bool hasRecord, bool checkExceptFor>
      bool examineMoves(QuiescenceRecord *record, int& curVal, 
			const Move *first, const Move *last, 
			int& alpha, int beta, int depth, eval_t ev,
			Position exceptFor=OFFBOARD);
      /**
       * P が敵の PTYPE を取る手を生成する．
       * @param exceptFor これを取る手は除く
       */
      template <Player P, Ptype PTYPE, bool checkExceptFor>
      void generateCaptureMoves(MoveVector& moves, Piece exceptFor) const;
      /**
       * P が敵の target を取る手を生成する．
       */
      template <Player P>
      void generateCaptureMoves(Piece target, MoveVector& moves) const;
      template <Player P>
      void generatePromotionMoves(MoveVector& moves) const;
      template <Player P, Ptype PTYPE>
      void generatePromotionPtype(MoveVector& moves) const;
      /**
       * 単純な取り返しの探索.
       * PieceEval::computeDiffAfterMoveForRP と異なり，盤面を動かす．
       * 王手を正確に判定し，利きも伸びる
       */
      template <Player P>
      int takeBackValue(int alpha, int beta, eval_t ev, Move last_move);
      template <Player P>
      bool examineTakeBack(const MoveVector& moves,
			   int& cur_val, int& alpha, int beta, eval_t ev);

      /**
       * 末端の取り返し用. 二つthreatを求める
       * @param threat1 最大の脅威
       * @param threat2 2番目の脅威
       * @param calm_move_only 相手の利きがあるマスにはいかない
       */
      template <Player P, bool calm_move_only>
      bool examineTakeBack2(const MoveVector& moves,
			    int& threat2, int& threat1, int beta, eval_t ev);
      /** 末端の取り返し用 */
      template <Player P, Ptype PTYPE>
      bool generateAndExamineTakeBack2(MoveVector& moves, int& threat2, 
				       int& threat1, int beta, eval_t ev);

      template <Player P>
      int staticValueWithThreat(eval_t ev, int alpha);
      template <Player P>
      int staticValueWithThreat(eval_t ev)
      {
	return staticValueWithThreat<P>(ev, base_t::winValue(alt(P)));
      }
      int staticValueWithThreat(eval_t ev)
      {
	if (state.getTurn() == BLACK)
	  return staticValueWithThreat<BLACK>(ev);
	else
	  return staticValueWithThreat<WHITE>(ev);
      }
      int nodeCount() const { return node_count; }
    };

    /**
     * 安い駒の順にsort する.
     */
    struct SortCaptureMoves
    {
      /** 取り返しを考慮する．*/
      template <class State>
      static void sortByTakeBack(const State& state, MoveVector& moves);
      /** 取る駒は考えない．*/
      static void sortByMovingPiece(MoveVector& moves);
    };
  } // namespace search
  using search::QuiescenceSearch;
} // namespace osl


#endif /* _QUIESCENCESEARCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
