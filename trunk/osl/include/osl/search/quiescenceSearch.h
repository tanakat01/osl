/* quiescenceSearch.h
 */
#ifndef _QUIESCENCESEARCH_H
#define _QUIESCENCESEARCH_H

#include "osl/search/searchEvalBase.h"
#include "osl/search/searchWindow.h"
#include "osl/search/quiescenceRecord.h"
#include "osl/eval/pieceEval.h"
#include "osl/state/numEffectState.h"
#include "osl/pathEncoding.h"
namespace osl
{
  namespace container
  {    
    class MoveVector;
  }
  namespace hash
  {
    class HashKey;
  }
  namespace search
  {
    class SimpleHashTable;

    template <class State>
    struct NullCheckmater
    {
      template <Player P>
      bool isWinningStateByOracleLastMove(State&, PathEncoding, Move&, Move,
					  unsigned short&)
      {
	return false;
      }
      template <Player P>
      bool isWinningStateByOracle(State&, PathEncoding, Move&, unsigned short&)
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
      enum { MaxDepth = 8 };
      enum { FirstThreat = 6, SecondThreat = 2 };
      enum MoveType { UNKNOWN, ESCAPE, CAPTURE, PROMOTE };
    };

    /**
     * 取り合い探索 (静止探索).
     *
     * - 試すのは取る手と成る手のみ
     * - KFEND流 http://www31.ocn.ne.jp/~kfend/inside_kfend/quiescence.html
     * - 高速化のため末端の取り返しは，一直線に読む
     * - 合駒が無駄かどうかを考慮する
     * - 「逃れることができない脅威」はまだ実装していない
     * - 末端の成る手は，飛車と角だけで，取り返されない場合だけ
     *
     * TODO:
     * - 将来は，逃げる手，有効王手も候補?
     *
     * @param State HashEffectStateまたは NumEffectState 
     */
    template <class State, class EvalT, class Checkmate=NullCheckmater<State> >
    class QuiescenceSearch : protected SearchEvalBase<EvalT>, private QSearchTraits
    {
      typedef SearchEvalBase<EvalT> base_t;
      State& state;
      SimpleHashTable& table;
      Checkmate *checkmate_searcher;
      PathEncoding path;
      int root_depth;
      /**
       * 探索ノード数
       */
      int node_count;
      /** rootからの深さ */
      int depthFromRoot() const 
      {
	return path.getDepth() - root_depth;
      }
      /** 残り深さ */
      int depth() const 
      {
	return QSearchTraits::MaxDepth - depthFromRoot();
      }
    public:
      typedef typename base_t::eval_t eval_t;
      typedef typename State::effect_state_t effect_state_t;
      using base_t::isWinValue;

      typedef container::MoveVector MoveVector;
    
      QuiescenceSearch(State& s, SimpleHashTable& t, Checkmate *c=0)
	: state(s), table(t), checkmate_searcher(c), path(s.getTurn()),
	  root_depth(path.getDepth()), node_count(0)
      {
      }
      QuiescenceSearch(const PathEncoding& p,
		       State& s, SimpleHashTable& t, Checkmate *c=0)
	: state(s), table(t), checkmate_searcher(c), path(p),
	  root_depth(path.getDepth()), node_count(0)
      {
      }
      template <Player P>
      int search(eval_t ev, Move last_move)
      {
	assert(last_move.player() == alt(P));
	assert(state.getTurn() == P);
	return search<P>(base_t::windowMax(alt(P)), base_t::windowMax(P), 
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
	assert(last_move.player() == alt(P));
	const int pawn_value = eval_t::captureValue(newPtypeO(alt(P),PAWN));
	const int alpha = EvalTraits<P>::max
	  (base_t::windowMax(alt(P)), 
	   window.beta() - eval::delta(P) - pawn_value/4);
	const int beta = EvalTraits<P>::min
	  (base_t::windowMax(P), 
	   window.beta()+eval::delta(P) + pawn_value/4);
	return search<P>(alpha, beta, ev, last_move);
      }
      template <Player P>
      int search(const AlphaBetaWindow& window, eval_t ev, Move last_move)
      {
	assert(last_move.player() == alt(P));
	return search<P>(window.alpha()-EvalTraits<P>::delta, 
			 window.beta()+EvalTraits<P>::delta, ev, last_move);
      }
      template <Player P>
      int search(int alpha, int beta, eval_t ev, Move last_move);
    private:
      template <Player P, bool has_record> inline
      int searchMain(QuiescenceRecord *record, 
		     int alpha, int beta, eval_t ev, Move last_move);
      template <bool has_record, class TYPE> inline
      bool isRecorded(QuiescenceRecord *record, TYPE type)
      {
	return has_record && record->cacheFlags().isGenerated(type);
      }
      template <bool has_record, class TYPE> inline
      void recordGeneration(QuiescenceRecord *record, TYPE type, 
			    const MoveVector& moves);
      /**
       * PTYPE を取る手を生成して examineMoves を呼ぶ
       * @return cut できるか
       */
      template <Player P, Ptype PTYPE, bool has_record>
      bool examineCapture(QuiescenceRecord *record,
			  int& curVal, MoveVector& working, int& alpha, 
			  int beta, eval_t ev, Piece lastPiece);
      template <Player P, bool has_record>
      int staticValue(eval_t ev, int alpha, QuiescenceRecord *record);
    public:
      /**
       * @return cut できるか
       * @param dont_capture TakeBack で試した手を後から重複して試さないために使う.
       *   template parameter の has_dont_capture がtrue の時だけ見る
       */
      template <Player P, bool has_record, bool has_dont_capture, MoveType move_type>
      bool examineMoves(QuiescenceRecord *record, int& curVal, 
			const Move *first, const Move *last, 
			int& alpha, int beta, eval_t ev,
			Position dont_capture=Position::STAND());
      /**
       * P が敵の PTYPE を取る手を生成する．
       * @param dont_capture これを取る手は除く
       */
      template <Player P, Ptype PTYPE, bool has_dont_capture>
      void generateCaptureMoves(MoveVector& moves, Piece dont_capture) const;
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
       * @param attack_piece last_move が王手回避の時に王手をかけていた駒
       */
      template <Player P>
      int takeBackValue(int alpha, int beta, eval_t ev, Move last_move,
			Piece last_attack_piece=Piece::EMPTY());
      template <Player P>
      bool examineTakeBack(const MoveVector& moves,
			   int& cur_val, int& alpha, int beta, eval_t ev,
			   Piece king_attack_piece=Piece::EMPTY());

      /**
       * 末端の取り返し用. 二つthreatを求める
       * @param threat1 最大の脅威
       * @param threat2 2番目の脅威
       * @param calm_move_only 相手の利きがあるマスにはいかない
       * @param king_attack_piece P に王手をかけている駒(のうちの一つ)
       */
      template <Player P, bool calm_move_only>
      bool examineTakeBack2(const MoveVector& moves,
			    int& threat2, int& threat1, int beta, int beta2, eval_t ev);
      /** 末端の取り返し用.
       * 各取れる駒毎に指手を生成して examineTakeBack2 を呼ぶ
       */
      template <Player P, Ptype PTYPE>
      bool generateAndExamineTakeBack2(MoveVector& moves, int& threat2, 
				       int& threat1, int beta1, int beta2, eval_t ev);

      template <Player P>
      int staticValueWithThreat(eval_t ev, int alpha);
      template <Player P>
      int staticValueWithThreat(eval_t ev)
      {
	return staticValueWithThreat<P>(ev, base_t::winByCheckmate(alt(P)));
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
      static void sortByTakeBack(const NumEffectState& state, 
				 container::MoveVector& moves);
      /** 取る駒は考えない．*/
      static void sortByMovingPiece(container::MoveVector& moves);
      /** 取る駒は考えない．from が一致する指手優先 */
      static void sortBySpecifiedPiece(container::MoveVector& moves, 
				       Position from);
    };
  } // namespace search
  using search::QuiescenceSearch;
} // namespace osl


#endif /* _QUIESCENCESEARCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
