/* alphaBeta.h
 */
#ifndef _ALPHA_BETA_H
#define _ALPHA_BETA_H

#include "osl/search/realizationProbability.h"
#include "osl/search/searchBase.h"
#include "osl/search/searchWindow.h"
#include "osl/search/killerMoveTable.h"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/evalTraits.h"

#ifndef USE_CHECKMATE
#  define USE_CHECKMATE 1
#endif

namespace osl
{
  class MoveStack;
  class MoveLogProbSet;
  class MoveLogProbVector;
  namespace search
  {
    class SimpleHashRecord;
    class SimpleHashTable;
    /**
     * 実現確率を用いた alpha beta 探索.
     *
     * 内部状態に state, 現在の limit, root での depth, limit, 等を持つ．
     * 
     * null window search と alpha beta search を実装する．
     * 共通の構造:
     * - searchAllMoves:
     *   - 全ての指手を作って評価をする．
     *   - カテゴリ毎に examineMoves を呼び出す．
     * - examineMoves: 各指手毎に引数で与えられた policy を呼ぶ．
     * - policy はヘルパクラスで、本体のメソッド fooSearch を呼ぶ．
     *   fooSearch はカット出来るかどうかを返す
     * - fooSearch は searchWithMove 経由で ApplyMove::doUndoMove を行ない，
     *   更にヘルパを経由して fooSearchAfterMove が呼ばれる．
     *   fooSearchAfterMove は再帰的に searchAllMoves を呼び，最善手の評価値を返す．
     *
     * 1. null window search の場合
     *
     *   mtdf から呼ぶ関係で，入口があるmoveを指した時の値を調べる関数
     *   
     *   nullWindowSearchAfterMove は以下の機能を持つ。
     *   - null window search
     *   - 再探索
     *   - 再々探索 (mtdf の null window に特有)
     *   
     * 2. 通常の alpha beta
     *   
     *   入口は全てのmoveを調べて値を返す関数
     *
     *   alphaBetaSearchAfterMove:
     *   - null window search (alpha 値を更新するか)
     *   - alpha beta search (alpha beta 探索 + 探索延長)
     *   
     */
    template<typename State, typename MoveGenerator,
	     typename Table=SimpleHashTable, 
	     typename Recorder=NullRecorder, 
	     typename Probabilities=RealizationProbability>
    class AlphaBeta
      : public SearchBase<State,MoveGenerator,Table,Recorder,RealizationProbability>
    {
      typedef SearchBase<State,MoveGenerator,Table,Recorder,RealizationProbability> base_t;
    public:
      typedef State state_t;
      typedef typename State::effect_state_t effect_state_t;
      typedef typename State::eval_t eval_t;
    
      typedef MoveGenerator MoveGenerator_t; // 名前のつけ方どうする?
      typedef Probabilities Probabilities_t;
      typedef AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities> 
      alpha_beta_t;
      /** 再探索や，指手生成でより確率の高い手があったときに無視する範囲 */
      static const int reSearchLimitMargin = 80;
#if 0
      /** comment for debug */
    private:
#endif
      State state;
      int rootDepth;
      int rootLimit;
      int curLimit;

      typedef DualCheckMateSearcher<typename State::hash_state_t> checkmate_t;
      checkmate_t& checkmateSearcher;
      MoveStack& history;
      KillerMoveTable killerMoves;
      /** NullWindow search では window をstack に積む必要がない */
      NullWindow nullWindow;
    public:
      NullWindow getNullWindow() const { return nullWindow; }
      int curDepth() const;
      int getCurLimit() const { return curLimit; }
    public:
      explicit AlphaBeta(const State& s, checkmate_t& checker,
			 MoveStack& moves, Table *t,
			 const Recorder& r=Recorder());
      ~AlphaBeta();

      /**
       * state のコピーを行う.
       *
       * this->state は探索終了後も保存されるが，探索中に exception が起こると
       * 破壊されている
       */
      void setState(const State& s);
      /** 
       * entrance of null window search.
       *
       * rootDepth, curLimit are initialized here.
       */
      template <Player P>
      int nullWindowSearch(int threshold, const MoveLogProb& move, 
			   int limit);
      /** 
       * entrance of alpha beta window search.
       *
       * see http://www.logos.t.u-tokyo.ac.jp/~gekisashi/algorithm/re_search.html.
       * rootDepth, curLimit are initialized here.
       */
      template <Player P>
      int alphaBetaSearch(AlphaBetaWindow window, MoveLogProb& bestMove,
			  int limit);
      int alphaBetaSearch(MoveLogProb& bestMove, int limit)
      {
	const Player P = state.getTurn();
	AlphaBetaWindow fullWindow(winValue(alt(P)), winValue(P));
	if (P == BLACK)
	  return alphaBetaSearch<BLACK>(fullWindow, bestMove, limit);
	else
	  return alphaBetaSearch<WHITE>(fullWindow, bestMove, limit);
      }
    
      /**
       * entrance of alpha beta iterative search.
       *
       * MTDF::computeBestMoveIteratively は lastMove を引数に取るが
       * lastMove を活用したい時はあらかじめ history にいれておく
       */
      Move computeBestMoveIteratively(int limit,
				      const int step=100, 
				      const int initialLimit=600,
				      int nodeLimit=1600000);

      /**
       * (private) 
       * 再探索を含め move を探索し，maxVal と bestMove を(可能なら)更新する.
       *
       * @return cut できるか
       * @param maxVal max(val,maxVal) に更新される
       * @param bestMoveExtension true の場合 cut しない場合でも最善手は再探索。
       *   false なら cut する場合だけ再探索。
       */
      template<Player P, bool bestMoveExtension>
      bool nullWindowSearch(const MoveLogProb& move, 
			    int& maxVal, MoveLogProb& bestMove);
      /**
       * (private) 
       * 再探索を含め move を探索し，maxVal と bestMove を(可能なら)更新する.
       *
       * このメソッドの前にPの手番で doMove が行われて，今は alt(P) の手番
       * このメソッドを抜けると undoMove されて Pの手番に戻る
       * @return P の視点で最善手の評価値
       * @param baseVal 評価値を更新したとみなして再探索をする基準
       * @param bestMoveExtension true の場合 cut しない場合でも最善手は再探索。
       *   false なら cut する場合だけ再探索。
       */
      template<Player P, bool bestMoveExtension>
      int nullWindowSearchAfterMove(const MoveLogProb& move, 
				    int baseVal);

      /** (private) */
      template <Player P>
      bool alphaBetaSearch(const MoveLogProb& move, AlphaBetaWindow& window, 
			   int& baseVal, MoveLogProb& bestMove);
      /** (private) 
       * 注意: nullWindow は破壊される
       */
      template <Player P>
      int alphaBetaSearchAfterMove(const MoveLogProb& move, 
				   AlphaBetaWindow window, 
				   MoveLogProb& bestMove);

    private:
      /**
       * move を指した後の評価値を求める
       *
       * move に対して doUndoMove を行ない、中で Helper のコードを実行する。
       * 
       * @param P 手番
       * @param Helper 着手後に実行するコード
       * @param baseVal 評価値を更新したとみなして再探索をする基準
       *   (null window search の場合)
       * @return 評価値
       */
      template<Player P, class Helper>
      void searchWithMove(const MoveLogProb& move, Helper& helper);
    public:
      /**
       * (private)指手を作って評価する
       * 
       * friend 宣言が冗長になるためpublicにおいているが，結果が内部状態に依存する
       * ため実質はprivate。
       * @param maxval P の手を試した上での評価値
       * @param P 手番
       * @param Policy examineMoves でどのメソッドを呼ぶかを抽象化したもの。
       * @param bestMove 最善手 反則勝の時などでは代入されない。
       * @return 最善手の評価値
       */
      template<Player P, class Policy>
      int searchAllMoves(const Policy&, MoveLogProb& bestMove);

      /**
       * (private) moves を全部試して，結果を bestmove と maxVal に代入する.
       *
       * @param moves 手の塊。多くの場合一つのカテゴリが作ったもの
       * @param tried 既にその手を読んだかどうかを確かめる
       * @param helper 各指手毎に実行するコード
       *   null window search の場合は nullWindowSearch が呼ばれる
       * @param isKingEscape 王手を避ける手
       * @param P turn
       * @return 次のカテゴリを試す必要があるか
       */
      template<Player P, class Helper, bool isKingEscape>
      bool examineMoves(const char *categoryName, const MoveLogProbVector& moves,
			const Helper&,
			MoveLogProb& bestMove, int& maxVal, MoveLogProbSet& tried);
      template<Player P, class Helper>
      bool examineMoves(const char *categoryName, const MoveLogProbVector& moves,
			const Helper&, MoveLogProb& bestMove, int& maxVal);
    }; // class AlphaBeta
  } // namespace search
  using search::AlphaBeta;
} // namespace osl

#endif /* _ALPHA_BETA_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
