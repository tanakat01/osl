/* nullWindowSearchPolicy.h
 */
#ifndef SEARCH_NULLWINDOWSEARCHPOLICY
#define SEARCH_NULLWINDOWSEARCHPOLICY

#include "osl/search/nullWindowSearch.h"
namespace osl
{
  namespace search
  {
    namespace null_window
    {
      /**
       * examineMoves 経由で実行するコード
       */
      template <typename NullWindowSearch, Player P,
		bool bestMoveExtension>
      struct NullWindowSearchPolicy
      {
	NullWindowSearch *searcher;
	NullWindow my_window;
	NullWindowSearchPolicy(NullWindowSearch *s, NullWindow window) 
	  : searcher(s), my_window(window)
	{
	}
	/** @return cut できるか */
	bool searchWithMove(const SearchMove& ml, int& maxVal, 
			    SearchMove& best_move) const
	{
	  return (*searcher).template
	    nullWindowSearch<P,bestMoveExtension>
	    (ml, maxVal, best_move);
	}
	static const bool isBestMoveExtension = bestMoveExtension;
	const NullWindow window() const { return my_window; }
	template <class Recorder>
	TableHit isOutOfWindow(Player p, const SimpleHashRecord& record, 
			   int limit, int& val, const Recorder& recorder) const
	{
	  assert(P == p);
	  return NullWindowUtil<P,NullWindowSearch,bestMoveExtension>::
	    isOutOfWindow(record, limit, my_window, val, recorder);
	}
	void recordToTable(Player p,
			   SimpleHashRecord *record, int limit, 
			   const SearchMove& best_move, int val) const
	{
	  assert(P == p);
	  assert(record);
	  assert(limit >= 0);
	  if (EvalTraits<P>::betterThan(val, my_window.alpha()))
	  {
	    searcher->recordLowerBound(P, record, limit, best_move, val);
	  }
	  else
	  {
	    assert(EvalTraits<P>::betterThan(my_window.alpha(), val));
	    searcher->recordUpperBound(P, record, limit, best_move, val);
	  }
	}
      };
    } // namespace null_window
  } // namespace search
} // namespace osl


#endif /* SEARCH_NULLWINDOWSEARCHPOLICY */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
