/* SearchFramework.h
 */
#ifndef _SEARCH_FRAMEWORK_H
#define _SEARCH_FRAMEWORK_H

#include "osl/search/realizationProbability.h"
#include "osl/search/searchBase.h"
#include "osl/search/searchState.h"
#include "osl/search/searchWindow.h"
#include "osl/search/passCounter.h"
#include "osl/eval/evalTraits.h"
#include "osl/eval/concept.h"

#ifdef OSL_SMP
#  include "osl/search/checkmateSearcherHolder.h"
#  include <boost/shared_ptr.hpp>
#endif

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
	     typename Table, typename Recorder, 
	     typename Probabilities=RealizationProbability>
    class SearchFramework
      : public SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities>,
	public SearchState
    {
      BOOST_CLASS_REQUIRE(Eval, osl::eval, Concept);
      typedef SearchBase<Eval,MoveGenerator,Table,Recorder,Probabilities> base_t;
    public:
      typedef Eval eval_t;
      typedef MoveGenerator MoveGenerator_t; // 名前のつけ方どうする?
      typedef Probabilities Probabilities_t;
    protected:
      eval_t eval;
    private:
      PassCounter pass_count;
#ifdef OSL_SMP
      typedef CheckmateSearcherHolder<checkmate_t> holder_t;
      boost::shared_ptr<holder_t> checkmate_holder;
#endif
      size_t node_count;
    public:
      explicit SearchFramework(const HashEffectState& s, checkmate_t& checker,
			       Table *t, Recorder& r);
      SearchFramework(const SearchFramework&);
      ~SearchFramework();

      bool abort(Move) const;
      size_t nodeCount() const { return node_count; }
    protected:
      /**
       * move を指した後の評価値を求める
       *
       * move に対して doUndoMove を行ない、中で Helper のコードを実行する。
       * @move 指手. 
       *   CAVEAT: &move がスタックにあると並列化したときに問題を起こす。
       *   SimpleHashRecord 上にあるものを使うようにする必要がある。
       * @param P 手番
       * @param Helper 着手後に実行するコード
       * @param baseVal 評価値を更新したとみなして再探索をする基準
       *   (null window search の場合)
       * @return 評価値
       */
      template<Player P, class Helper>
      int searchWithMove(const SearchMove& move, Helper& helper);
    public:
      const eval_t& getEval() const { return eval; }
      template<Player P, class Policy>
      int quiescenceValue(const Policy&);
      template<Player P>
      int quiescenceValue(int alpha, int beta, int depth=8 /* QSearchTraits::MaxDepth */);
      /**
       * move が静止探索の観点から問題ない指手かどうかを検証.
       * @param pawn_sacrifice この枚数の歩損までは許す
       */
      bool isReasonableMove(Move move, int pawn_sacrifice);
      // private:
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
      template<Player P, class Helper>
      bool examineOneMove(const SearchMove& move,
			  const Helper&, SearchMove& best_move, int& max_value);
#ifdef OSL_SMP
      /**
       * moves のindex以降を試す．
       * @return try_next.
       */
      template<Player P, class Helper>
      bool examineMovesPar(boost::shared_ptr<SearchMoveVector> moves,
			   size_t index,
			   const Helper&, SearchMove& best_move, int& max_value);
      void shareCheckmateHolder(boost::shared_ptr<holder_t>&);
#endif
    }; // class SearchFramework
  } // namespace search
} // namespace osl

#endif /* _SEARCH_FRAMEWORK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
