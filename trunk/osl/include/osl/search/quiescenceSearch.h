/* quiescenceSearch.h
 */
#ifndef _QUIESCENCESEARCH_H
#define _QUIESCENCESEARCH_H

#include "osl/pieceEval.h"
#include "osl/search/searchEvalBase.h"
#include "osl/search/searchWindow.h"
namespace osl
{
  class MoveVector;
  class HashKey;
  namespace search
  {
    class SimpleHashTable;
    /**
     * 取り合い探索
     *
     * - 試すのは取る手のみ
     *
     * TODO:
     * - 将来は，成る手，逃げる手，有効王手も候補?
     *
     * @param State 現在は NumEffectState が標準
     */
    template <class State, class EvalT>
    class QuiescenceSearch : protected SearchEvalBase<EvalT>
    {
      typedef SearchEvalBase<EvalT> base_t;
      State& state;
      SimpleHashTable& table;
    public:
      static const int maxDepth = 9;
      typedef typename base_t::eval_t eval_t;
      using base_t::isWinValue;
    
      QuiescenceSearch(State& s, SimpleHashTable& t) : state(s), table(t)
      {
      }
      template <Player P>
      int search(eval_t ev, Position lastTo)
      {
	assert(getOwner(state.getPieceOnBoard(lastTo)) == alt(P));
	return search<P>(base_t::winValue(alt(P)), base_t::winValue(P), 
			 maxDepth, ev, lastTo);
      }
      int search(Player P, eval_t ev, Position lastTo)
      {
	if (P == BLACK)
	  return search<BLACK>(ev, lastTo);
	else
	  return search<WHITE>(ev, lastTo);
      }

      template <Player P>
      int search(NullWindow window, eval_t ev, Position lastTo)
      {
	const int beta = EvalTraits<P>::min
	  (base_t::winValue(P), 
	   window.beta()+base_t::delta(P)
	   +eval_t::getCaptureVal(newPtypeO(alt(P),PAWN)));
	return search<P>(base_t::winValue(alt(P)), beta, maxDepth, ev, lastTo);
      }
      template <Player P>
      int search(const AlphaBetaWindow& window, eval_t ev, Position lastTo)
      {
	return search<P>(window.alpha(), window.beta(), maxDepth, ev, lastTo);
      }
      template <Player P>
      int search(int alpha, int beta, int depth, eval_t ev, Position lastTo);
      template <Player P>
      int search(const HashKey& key,
		 int alpha, int beta, int depth, eval_t ev, Position lastTo);

      /**
       * @return cut できるか
       */
      template <Player P, bool allowCut>
      bool examineMoves(int& curVal, const MoveVector& moves, int& alpha, 
			int beta, int depth, eval_t ev);

      /**
       * P が敵の PTYPE を取る手を生成する．
       * @param exceptFor これを取る手は除く
       */
      template <Player P, Ptype PTYPE>
      void generateCaptureMoves(MoveVector& moves, Piece exceptFor) const;
      /**
       * P が敵の target を取る手を生成する．
       */
      template <Player P>
      void generateCaptureMoves(Piece target, MoveVector& moves) const;
    };
  } // namespace search
  using search::QuiescenceSearch;
} // namespace osl


#endif /* _QUIESCENCESEARCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
