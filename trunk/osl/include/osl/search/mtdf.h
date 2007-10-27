#ifndef _MTDF_H
#define _MTDF_H

#include "osl/search/searchTable.h"
#include "osl/search/searchBase.h"
#include "osl/search/searchFramework.h"
#include "osl/search/nullWindowSearch.h"
#include "osl/search/searchMoveSorter.h"
#include "osl/search/hasTimer.h"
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
    class BigramKillerMove;
    class MtdfParShared;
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
	     typename Recorder=CountRecorder, 
	     typename Probabilities=RealizationProbability>
    class MTDF 
      : public SearchBase<Eval,Table,Recorder,Probabilities>,
	public HasTimer
    {
      BOOST_CLASS_REQUIRE(Eval, osl::eval, Concept);
      typedef SearchBase<Eval,Table,Recorder,Probabilities> base_t;
    public:
      typedef MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities> mtdf_t;
      typedef NullWindowSearch<Eval,MoveGenerator,Table,Recorder,Probabilities> tester_t;
      typedef typename base_t::eval_t eval_t;
      typedef misc::RealTime RealTime;
      typedef DualCheckmateSearcher<> checkmate_t;
#ifdef OSL_SMP
      boost::shared_ptr<CheckmateSearcherHolder<checkmate_t> > checkmate_holder;
#endif
    private:
      int threshold;
      int lower_bound, upper_bound;
      checkmate_t *checkmate_searcher;
      tester_t memory_tester;
      RealTime timer;
      const MoveVector *root_ignore_moves;
    public:
      explicit MTDF(const HashEffectState& s, 
		    DualCheckmateSearcher<>& c,
		    Table& t, Recorder& r);
      ~MTDF();

      /**
       * threshold の初期値を設定
       */
      void setInitialGuess(int guess);
      /** threshold の初期値を推定 */
      void setInitialGuess();
#ifdef OSL_SMP
      void setCheckmateSearcher(checkmate_t *c, const Worker *w);
#endif
      bool isReasonableMove(Move move, int pawn_sacrifice=1);

      // 探索の入り口
      /** last_move を活用したい時はあらかじめ history にいれておく */
      void setHistory(const MoveStack& history)
      {
	memory_tester.setHistory(history);
      }
      void setRootIgnoreMoves(const MoveVector *rim) { root_ignore_moves = rim; }
      /**
       * 通常呼ばれるメソッド
       * @param limit 1400で最大14手先まで読む
       */
      const Move computeBestMove(int limit, const RealTime& timer=RealTime(60));
      /**
       * computeBestMove の iterative deepening version
       * @param limit controls search depth
       * @param nodeLimit maximum number of nodes
       * @param step iteration step. 
       */
      const Move computeBestMoveIteratively(int limit,
					    const int step=100, 
					    const int initialLimit=400,
					    int nodeLimit=1600000,
					    const misc::RealTime& timer
					    =misc::RealTime(60));

      const AlarmSwitch alarmSwitch();
      const BigramKillerMove& bigramKillerMove();
      void setBigramKillerMove(const BigramKillerMove& killers);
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
      void triageMovesSpeculatively(SearchMoveSorter<P>& higher_moves, int limit,
				    int jump);
    public:
      /**
       * トップレベル で moves の手を全部調べて 
       * lower_moves や higher_moves をメンテナンスする
       * また threshold を適切に変更する
       *
       * @param current_value 現在の最善手の値 betterThan<P>(threshold, current_value) が前提
       * @param lower_moves threshold を上回る手がなかったときに全ての手を良い順に保存する場所
       * @param higher_moves threshold を上回る手のみを良い順に保存する場所
       */
      template<Player P>
      void examineMoves(const char *category_name, int& current_value, 
			int limit, const SearchMoveVector& moves, 
			SearchMoveSorter<P>& lower_moves, 
			SearchMoveSorter<P>& higher_moves);
#ifdef OSL_SMP
      template<Player P>
      void examineMovesParBlock(const boost::shared_ptr<MtdfParShared>&,
				int limit, size_t first, size_t last);
      template<Player P>
      void examineMovesPar(int& current_value, 
			   int limit, const SearchMoveVector& moves, 
			   SearchMoveSorter<P>& lower_moves, 
			   SearchMoveSorter<P>& higher_moves);
#endif
      /** 
       * 生成された moves を out に集める
       */
      void gatherMoves(const MoveLogProbVector& moves,
		       SearchMoveSet& out);
    private:
      /**
       * move を探索し，max_value を(可能なら)更新する
       * @return cut できるか
       * @param val その move の val
       * @param max_value max(val,max_value) に更新される
       */
      template<Player P>
      bool testMove(const SearchMove& move, int& val, int& max_value, int limit);
    public:
      const DualCheckmateSearcher<> *
      checkmateSearcher() const { return checkmate_searcher; }
      const HistoryTable& historyTable() const { 
	return memory_tester.historyTable();
      }
    }; // class MTDF
  } // namespace search
  using search::MTDF;
} // namespace osl

#endif /* _MTDF_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
