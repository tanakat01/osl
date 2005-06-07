/* classify.tcc
 */
#ifndef _CLASSIFY_TCC
#define _CLASSIFY_TCC
      
#include "osl/category/classify.h"
#include "osl/category/categoryUtil.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/eval/pieceEval.h"
#include <algorithm>
#include <cassert>

template <class SubCategories>
void osl::category::Classify<SubCategories>::
generate(const CategoryEnv& env, MoveLogProbVector& out)
{
  MoveVector moves;
  move_action::Store store(moves);
  move_generator::AllMoves<NumEffectState,move_action::Store>::
    generateMoves(env.state->getTurn(),*env.state, store);
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    // TODO: ここで分類/確率を調べるコードを効率化したい
    // 例えば，drop moveではCaptureやPromoteはないなど
    const int max = CategoryTraits::maxProb();
    const int diff = PieceEval::
      computeDiffAfterMoveForRP(*env.state, *p);
    const int prob = getMinProb(SubCategories(), env, *p, diff, max);
    assert(prob);
    if (prob <= env.limit)
      out.push_back(*p, prob);
  }
}
      
template <class SubCategories>
template <class Head, class Tail>
int osl::category::Classify<SubCategories>::
getProb(CategoryList<Head,Tail>, const CategoryEnv& env, Move m, 
	int piece_value, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m,piece_value);
    if (r.first)
      return r.second;
    // fall thru
  }
  return getProb(Tail(), env, m, piece_value, cur);
}

template <class SubCategories>
template <class Head>
int osl::category::Classify<SubCategories>::
getProb(CategoryList<Head,NullCategory>, const CategoryEnv& env, Move m, 
	int piece_value, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> 
      r = CategoryUtil<Head>::getProbIf(env,m,piece_value);
    if (r.first)
      return r.second;
  }
  return cur;
}

template <class SubCategories>
template <class Head, class Tail>
int osl::category::Classify<SubCategories>::
getMinProb(CategoryList<Head,Tail>, const CategoryEnv& env, Move m, 
	   int piece_value, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r
      = CategoryUtil<Head>::getProbIf(env,m,piece_value);
    if (r.first)
      return getMinProb(Tail(), env, m, piece_value, std::min(cur,r.second));
    // fall thru
  }
  return getMinProb(Tail(), env, m, piece_value, cur);
}

template <class SubCategories>
template <class Head>
int osl::category::Classify<SubCategories>::
getMinProb(CategoryList<Head,NullCategory>, 
	   const CategoryEnv& env, Move m, int piece_value, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m,piece_value);
    if (r.first)
      return std::min(cur,r.second);
  }
  return cur;
}

#endif /* _CLASSIFY_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
