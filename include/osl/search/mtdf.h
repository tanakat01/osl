#ifndef _MTDF_H
#define _MTDF_H

/** 詰将棋ルーチンを呼ぶかどうか */
#define USE_CHECKMATE 1

#include "osl/search/searchTable.h"
#include "osl/search/searchBase.h"
#include "osl/search/alphaBeta.h"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/moveLogProbVector.h"
#include "osl/evalTraits.h"
#include "osl/loki.h"
#include "osl/applyMove.h"
#include "osl/moveSorter.h"
#include "osl/category/categoryList.h"
#include "osl/moveLogProbSet.h"
#include "osl/moveStack.h"

// for ptypeEvalTable in setInitialGuess()
#include "osl/pieceEval.h"


namespace osl
{
  namespace search
  {
    class SimpleHashTable;
    /**
     * MTDF
     *
     * @param MoveGenerator  CategoryList 
     *   例えば全幅探索なら FWMoveGenerator 。
     *   複数の generator を CategoryList<A,CategoryList<B,C> > などとリストを構成可能
     * @param State can be EvalState
     * @param Probabilities fullwidth の場合は FullWidthProbability を使う
     * @param Recorder 例えば NullMtdfRecorder
     *
     * null window 探索は AlphaBeta に任せ，
     * ここにはroot ノード付近のメソッドだけ書く
     */
    template<typename State, typename MoveGenerator,
	     typename Table=SimpleHashTable,
	     typename Recorder=NullRecorder, 
	     typename Probabilities=RealizationProbability>
    class MTDF 
      : public SearchBase<State,MoveGenerator,Table,Recorder,RealizationProbability>
    {
      typedef SearchBase<State,MoveGenerator,Table,Recorder,RealizationProbability> base_t;
    public:
      typedef MTDF<State,MoveGenerator,Table,Recorder,Probabilities> mtdf_t;
      typedef AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities> alpha_beta_t;
    private:
      State state;
      int lastF;
      DualCheckMateSearcher<typename State::hash_state_t> checkmateSearcher;
      MoveStack history;
      alpha_beta_t alphaBetaSearcher;
    public:
      explicit MTDF(State const& s, Table& t,
		    const Recorder& r=Recorder());
      ~MTDF();

      /**
       * 初期値を設定
       */
      void setInitialGuess(int guess) 
      {
	lastF = (guess & (~1)); 
	lastF -= delta(state.getTurn());
	assert(lastF % 2);
      }
      /** f の初期値を設定 */
      void setInitialGuess() { 
	setInitialGuess(state.getVal()-ptypeEvalTable.getDelta(state.getTurn()));
      }

      // 探索の入り口
      /**
       * 通常呼ばれるメソッド
       * @param limit 1400で最大14手先まで読む
       */
      Move computeBestMove(int limit,Move lastMove=MOVE_INVALID)
      {
	if (lastMove)
	  history.push(lastMove);
	Move bestMove;
	if (state.getTurn()==BLACK)
	  bestMove = computeBestMoveOfPlayer<BLACK>(limit,lastMove);
	else
	  bestMove = computeBestMoveOfPlayer<WHITE>(limit,lastMove);
	if (lastMove)
	  history.pop();
	return bestMove;
      }

      /**
       * computeBestMove の iterative deepening version
       * @param limit controls search depth
       * @param nodeLimit maximum number of nodes
       * @param step iteration step. 
       */
      Move computeBestMoveIteratively(int limit,
				      Move lastMove=MOVE_INVALID,
				      const int step=100, 
				      const int initialLimit=600,
				      int nodeLimit=1600000);

    private:
      // トップレベルの大きな関数
      /** メインの探索 */
      template<Player P>
      Move computeBestMoveOfPlayer(int limit,Move lastMove=MOVE_INVALID);
      /** 一度すべての手を眺めた後 */
      template<Player P>
      Move retryByLowerF(int limit, MtdfMoveSorter<P>& lowerMoves, MtdfMoveSorter<P>& higherMoves);
      /** 
       * F を越える複数の手の中で最善手を選ぶ
       *
       * 下限値の高い順に候補手を並べ，上から2番目以降を順に探索し、
       * 1番良い手の下限値+delta を越えないことを確認する。
       * 越えなければ1番目の手が最善手、越えるものがなければ並べ直してやり直し。
       *
       * @param lowerMoves F が高い状態で探索したので，現在の lastF を越える可能性が一応ある手の集合
       * @param higherMoves とあるF を越えた手の集合
       */
      template<Player P>
      Move selectBestMoveByHigherF(int limit, MtdfMoveSorter<P>& lowerMoves, MtdfMoveSorter<P>& higherMoves);
    public:
      /**
       * トップレベル で moves の手を全部調べて 
       * lowerMoves や higherMoves をメンテナンスする
       * また lastF を適切に変更する
       *
       * @param currentVal 現在の最善手の値 betterThan<P>(lastF, currentVal) が前提
       * @param lowerMoves lastF を上回る手がなかったときに全ての手を良い順に保存する場所
       * @param higherMoves lastF を上回る手のみを良い順に保存する場所
       */
      template<Player P>
      void examineMoves(const char *categoryName, int& currentVal, 
			int limit, const MoveLogProbVector& moves, 
			MtdfMoveSorter<P>& lowerMoves, 
			MtdfMoveSorter<P>& higherMoves);
      /** 
       * 生成された moves を out に集める
       */
      void gatherMoves(const MoveLogProbVector& moves,
		       MoveLogProbSet& out);
    private:
      /**
       * move を探索し，maxVal を(可能なら)更新する
       * @return cut できるか
       * @param val その move の val
       * @param maxVal max(val,maxVal) に更新される
       */
      template<Player P>
      bool testMove(const MoveLogProb& move, int& val,
		    int& maxVal, int limit);
    private:    
      // 小物
      template <Player P>
      bool lookUpTable(const State& state, int limit, 
		       const MoveLogProb **bestMove, int& val) const
      {
	const SimpleHashRecord *record = table->find(state.getHash());
	if (! record)
	  return false;
	NullWindow w(lastF);
	*bestMove = &(record->bestMove);
	return
	  base_t::template isOutOfWindow<P,NullWindow,false>
	  (*record, limit, w, val);
      }
    
      void recordToTable(const State& state, int limit, 
			 const MoveLogProb& bestMove, int val) const
      {
	base_t::recordToTable
	  (state, limit, NullWindow(lastF), bestMove, val);
      }
    public:
      const DualCheckMateSearcher<typename State::hash_state_t>&
      getCheckMateSearcher() const { return checkmateSearcher; }
    }; // class MTDF
  } // namespace search
  using search::MTDF;
} // namespace osl

#endif /* _MTDF_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
