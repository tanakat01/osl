/* nullWindowSearch.h
 */
#ifndef _NULLWINDOW_SEARCH_H
#define _NULLWINDOW_SEARCH_H

#include "osl/search/searchFramework.h"

namespace osl
{
  namespace search
  {
    /**
     * null window search.
     *
     *   mtdf から呼ぶ関係で，あるmoveを指した時の値を調べる関数が入口
     *   
     *   nullWindowSearchAfterMove は以下の機能を持つ。
     *   - null window search
     *   - 再探索
     *   - 再々探索
     */
    template<typename Eval, typename MoveGenerator,
	     typename Table=SimpleHashTable, 
	     typename Recorder=NullRecorder, 
	     typename Probabilities=RealizationProbability>
    class NullWindowSearch
      : public SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>
    {
      BOOST_CLASS_REQUIRE(Eval, osl::eval, Concept);
      typedef SearchFramework<Eval,MoveGenerator,Table,Recorder,
			      Probabilities> framework_t;
    protected:
      NullWindow null_window;
    public:
      const NullWindow nullWindow() const { return null_window; }
      explicit NullWindowSearch(const HashEffectState& s, 
				typename framework_t::checkmate_t& checker,
				MoveStack& moves, Table *t,
				const Recorder& r=Recorder());
      ~NullWindowSearch();
      
      /** 
       * entrance of null window search.
       * rootDepth, curLimit are initialized here.
       * @param P turn
       * @return estimate of evaluation after move
       */
      template <Player P>
      int nullWindowSearch(int threshold, const SearchMove& move, 
			   int limit);
      int nullWindowSearchOfTurn(int threshold, const SearchMove& move, 
				 int limit);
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
      bool nullWindowSearch(const SearchMove& move, 
			    int& maxVal, SearchMove& bestMove);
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
      int nullWindowSearchAfterMove(const SearchMove& move, int baseVal);
    private:
      template<Player P>
      int normalSearch(const SearchMove& moved, int logprob, 
		       int baseVal, SearchMove& bestMove);
    }; // class NullWindowSearch
  } // namespace search
  using search::NullWindowSearch;
} // namespace osl

#endif /* _NULLWINDOW_SEARCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
