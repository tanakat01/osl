/* SearchFramework.h
 */
#ifndef _SEARCH_FRAMEWORK_H
#define _SEARCH_FRAMEWORK_H

#include "osl/search/realizationProbability.h"
#include "osl/search/searchBase.h"
#include "osl/search/searchWindow.h"
#include "osl/search/killerMoveTable.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/eval/evalTraits.h"
#include "osl/eval/concept.h"
#include "osl/state/hashEffectState.h"
#include "osl/repetitionCounter.h"

namespace osl
{
  namespace container
  {
    class MoveStack;
    class SearchMoveSet;
    class MoveLogProbVector;
  }
  namespace search
  {
    using namespace container;

    class SimpleHashRecord;
    class SimpleHashTable;
    class SearchMoveVector;
    /**
     * 実現確率を用いた 探索の骨組.
     *
     * 内部状態に state, 現在の limit, root での depth, limit, 等を持つ．
     * 
     * null window search と alpha beta search が用いる
     * 共通の構造:
     * - searchAllMoves:
     *   - 全ての指手を作って評価をする．
     *   - カテゴリ毎に examineMoves を呼び出す．
     * - examineMoves: 各指手毎に引数で与えられた policy.searchWithMove を呼ぶ．
     * - policy はヘルパクラスで、本体のメソッド fooSearch を呼ぶ．
     *   fooSearch はカット出来るかどうかを返す
     * - fooSearch は searchWithMove 経由で ApplyMove::doUndoMove を行ない，
     *   更にヘルパを経由して fooSearchAfterMove が呼ばれる．
     *   fooSearchAfterMove は再帰的に searchAllMoves を呼び，最善手の評価値を返す．
     */
    template<typename Eval, typename MoveGenerator,
	     typename Table=SimpleHashTable, 
	     typename Recorder=NullRecorder, 
	     typename Probabilities=RealizationProbability>
    class SearchFramework
      : public SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities>
    {
      BOOST_CLASS_REQUIRE(Eval, osl::eval, Concept);
      typedef SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities> base_t;
    public:
      typedef Eval eval_t;
      typedef HashEffectState state_t;
      typedef HashEffectState hash_state_t;
      typedef state_t::effect_state_t effect_state_t;
    
      typedef MoveGenerator MoveGenerator_t; // 名前のつけ方どうする?
      typedef Probabilities Probabilities_t;
      /** 再探索や，指手生成でより確率の高い手があったときに無視する範囲 */
      static const int reSearchLimitMargin = 80;
    protected:
      state_t state;
      int rootDepth;
      int rootLimit;
      int curLimit;

      typedef DualCheckmateSearcher<hash_state_t> checkmate_t;
      checkmate_t& checkmateSearcher;
      MoveStack& history;
      PathEncoding path;
      eval_t eval;
      KillerMoveTable killerMoves;
      RepetitionCounter repetition_counter;
    public:
      int curDepth() const;
      int getCurLimit() const { return curLimit; }
    public:
      explicit SearchFramework(const state_t& s, checkmate_t& checker,
			       MoveStack& moves, Table *t,
			       const Recorder& r=Recorder());
      ~SearchFramework();

      /**
       * state のコピーを行う.
       *
       * this->state は探索終了後も保存されるが，探索中に exception が起こると
       * 破壊されている
       */
      void setState(const state_t& s);
      /** 
       * entrance of alpha beta window search.
       *
       * see http://www.logos.t.u-tokyo.ac.jp/~gekisashi/algorithm/re_search.html.
       * rootDepth, curLimit are initialized here.
       */
    
    protected:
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
       * @param record 現在の局面のrecord (0 なら必要に応じてallocateされる)
       * @param best_move 最善手 反則勝の時などでは代入されない。
       * @return 最善手の評価値
       */
      template<Player P, class Policy>
      int searchAllMoves(SimpleHashRecord *& record,
			 const Policy&, SearchMove& best_move);

      /**
       * (private) moves を全部試して，結果を bestmove と max_value に代入する.
       * recordがある場合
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
      bool examineMoves(const char *category_name, const MoveLogProbVector& moves,
			const Helper&, SearchMove& best_move, 
			int& max_value, SearchMoveSet& tried);
      /**
       * (private) moves を全部試して，結果を bestmove と max_value に代入する.
       * 既にrecordにある指手．
       */
      template<Player P, class Helper>
      bool examineMoves(const char *category_name, const SearchMoveVector& moves,
			const Helper&, SearchMove& best_move, int& max_value);
      /**
       * (private) moves を全部試して，結果を bestmove と max_value に代入する.
       * recordがない場合
       */
      template<Player P, class Helper, bool isKingEscape>
      bool examineMoves(const char *category_name, const MoveLogProbVector& moves,
			const Helper&, SearchMove& best_move, int& max_value);
    }; // class AlphaBeta
  } // namespace search
} // namespace osl

#endif /* _SEARCH_FRAMEWORK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
