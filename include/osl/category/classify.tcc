/* classify.tcc
 */
#ifndef _CLASSIFY_TCC
#define _CLASSIFY_TCC
      
#include "osl/category/classify.h"
#include "osl/category/categoryUtil.h"
#include "osl/category/classify.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/pieceEval.h"
#include "osl/pieceEval.tcc"
#include <algorithm>
#include <cassert>

template <class SubCategories>
void osl::category::Classify<SubCategories>::
generate(const CategoryEnv& env, MoveLogProbVector& out)
{
  typedef move_classifier::PlayerMoveAdaptor<move_classifier::PawnDropCheckmate>
    PawnDropCheckmate_t;
  MoveVector moves;
  move_action::Store store(moves);
  move_generator::AllMoves<NumEffectState,move_action::Store>::
    generateMoves(env.state->getTurn(),*env.state, store);
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (PawnDropCheckmate_t::isMember(*env.state, *p))
      continue;
    // TODO: ここで分類/確率を調べるコードを効率化したい
    // 例えば，drop moveではCaptureやPromoteはないなど
    const int max = env.limit+1;
    const int diff = PieceEval::
      computeDiffAfterMoveForRP(*env.state, *p);
    const int prob = getMinProb(SubCategories(), env, *p, diff, max);
    assert(prob);
    if (prob < max)
      out.push_back(*p,prob);
  }
}
      
template <class SubCategories>
template <class Head, class Tail>
int osl::category::Classify<SubCategories>::
getProb(CategoryList<Head,Tail>, const CategoryEnv& env, Move m, 
	int pieceValue, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m,pieceValue);
    if (r.first)
      return r.second;
    // fall thru
  }
  return getProb(Tail(), env, m, pieceValue, cur);
}

template <class SubCategories>
template <class Head>
int osl::category::Classify<SubCategories>::
getProb(CategoryList<Head,NullCategory>, const CategoryEnv& env, Move m, 
	int pieceValue, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> 
      r = CategoryUtil<Head>::getProbIf(env,m,pieceValue);
    if (r.first)
      return r.second;
  }
  return cur;
}

template <class SubCategories>
template <class Head, class Tail>
int osl::category::Classify<SubCategories>::
getMinProb(CategoryList<Head,Tail>, const CategoryEnv& env, Move m, 
	   int pieceValue, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r
      = CategoryUtil<Head>::getProbIf(env,m,pieceValue);
    if (r.first)
      return getMinProb(Tail(), env, m, pieceValue, std::min(cur,r.second));
    // fall thru
  }
  return getMinProb(Tail(), env, m, pieceValue, cur);
}

template <class SubCategories>
template <class Head>
int osl::category::Classify<SubCategories>::
getMinProb(CategoryList<Head,NullCategory>, 
	   const CategoryEnv& env, Move m, int pieceValue, int cur)
{
  if (MinProb<Head>::minProb() < cur)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m,pieceValue);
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
