#ifndef _MTDF_H
#define _MTDF_H

#include "osl/search/searchTable.h"
#include "osl/search/searchBase.h"
#include "osl/search/searchFramework.h"
#include "osl/search/nullWindowSearch.h"
#include "osl/search/searchMoveSorter.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/container/moveStack.h"
#include "osl/eval/concept.h"
#include "osl/misc/realTime.h"

namespace osl
{
  namespace search
  {
    class SimpleHashTable;
    class SearchMove;
    /**
     * MTDF
     *
     * @param MoveGenerator  CategoryList 
     *   例えば全幅探索なら FWMoveGenerator 。
     *   複数の generator を CategoryList<A,CategoryList<B,C> > などとリストを構成可能
     * @param Eval PieceEval or PiecePairEval
     * @param Probabilities fullwidth の場合は FullWidthProbability を使う
     * @param Recorder 例えば NullMtdfRecorder
     *
     * null window 探索は AlphaBeta に任せ，
     * ここにはroot ノード付近のメソッドだけ書く
     */
    template<typename Eval, typename MoveGenerator,
	     typename Table=SimpleHashTable,
	     typename Recorder=NullRecorder, 
	     typename Probabilities=RealizationProbability>
    class MTDF 
      : public SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities>
    {
      BOOST_CLASS_REQUIRE(Eval, osl::eval, Concept);
      typedef SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities> base_t;
    public:
      typedef MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities> mtdf_t;
      typedef NullWindowSearch<Eval,MoveGenerator,Table,Recorder,Probabilities> tester_t;
      typedef typename base_t::eval_t eval_t;
      typedef misc::RealTime RealTime;
      typedef DualCheckmateSearcher<HashEffectState> checkmate_t;
    private:
      HashEffectState state;
      int threshold;
      checkmate_t& checkmate_searcher;
      MoveStack history;
      tester_t memory_tester;
      RealTime timer;
    public:
      explicit MTDF(const HashEffectState& s, 
		    DualCheckmateSearcher<HashEffectState>& c,
		    Table& t, const Recorder& r=Recorder());
      ~MTDF();

      /**
       * threshold の初期値を設定
       */
      void setInitialGuess(int guess);
      /** threshold の初期値を推定 */
      void setInitialGuess();

      // 探索の入り口
      /** last_move を活用したい時はあらかじめ history にいれておく */
      void setHistory(const MoveStack& history)
      {
	this->history = history;
      }
      /**
       * 通常呼ばれるメソッド
       * @param limit 1400で最大14手先まで読む
       */
      const Move computeBestMove(int limit,
				 const RealTime& timer=RealTime(60))
      {
	this->timer = timer;
	Move best_move;
	if (state.getTurn()==BLACK)
	  best_move = computeBestMoveOfPlayer<BLACK>(limit);
	else
	  best_move = computeBestMoveOfPlayer<WHITE>(limit);
	return best_move;
      }

      /**
       * computeBestMove の iterative deepening version
       * @param limit controls search depth
       * @param nodeLimit maximum number of nodes
       * @param step iteration step. 
       */
      const Move computeBestMoveIteratively(int limit,
					    const int step=100, 
					    const int initialLimit=600,
					    int nodeLimit=1600000,
					    const misc::RealTime& timer
					    =misc::RealTime(60));

    private:
      // トップレベルの大きな関数
      /** メインの探索 */
      template<Player P>
      const Move computeBestMoveOfPlayer(int limit);
      /** 一度すべての手を眺めた後 */
      template<Player P>
      const Move retryByLowerF(SimpleHashRecord *record, int limit, 
			       SearchMoveSorter<P>& lower_moves, SearchMoveSorter<P>& higher_moves);
      /** 
       * F を越える複数の手の中で最善手を選ぶ
       *
       * 下限値の高い順に候補手を並べ，上から2番目以降を順に探索し、
       * 1番良い手の下限値+delta を越えないことを確認する。
       * 越えなければ1番目の手が最善手、越えるものがなければ並べ直してやり直し。
       *
       * @param lower_moves F が高い状態で探索したので，現在の threshold を越える可能性が一応ある手の集合
       * @param higher_moves とあるF を越えた手の集合
       */
      template<Player P>
      const Move selectBestMoveByHigherF(SimpleHashRecord *record, int limit, 
					 SearchMoveSorter<P>& lower_moves, SearchMoveSorter<P>& higher_moves);
      template <Player P>
      void triageMovesSpeculatively(SearchMoveSorter<P>& higher_moves, int limit);
    public:
      /**
       * トップレベル で moves の手を全部調べて 
       * lower_moves や higher_moves をメンテナンスする
       * また threshold を適切に変更する
       *
       * @param currentVal 現在の最善手の値 betterThan<P>(threshold, currentVal) が前提
       * @param lower_moves threshold を上回る手がなかったときに全ての手を良い順に保存する場所
       * @param higher_moves threshold を上回る手のみを良い順に保存する場所
       */
      template<Player P>
      void examineMoves(const char *categoryName, int& currentVal, 
			int limit, const SearchMoveVector& moves, 
			SearchMoveSorter<P>& lower_moves, 
			SearchMoveSorter<P>& higher_moves);
      /** 
       * 生成された moves を out に集める
       */
      void gatherMoves(const MoveLogProbVector& moves,
		       SearchMoveSet& out);
    private:
      /**
       * move を探索し，maxVal を(可能なら)更新する
       * @return cut できるか
       * @param val その move の val
       * @param maxVal max(val,maxVal) に更新される
       */
      template<Player P>
      bool testMove(const SearchMove& move, int& val, int& maxVal, int limit);
    public:
      const DualCheckmateSearcher<HashEffectState>&
      checkmateSearcher() const { return checkmate_searcher; }
    }; // class MTDF
  } // namespace search
  using search::MTDF;
} // namespace osl

#endif /* _MTDF_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
