/* classify.tcc
 */
#ifndef _CLASSIFY_TCC
#define _CLASSIFY_TCC
      
#include "osl/category/classify.h"
#include "osl/category/categoryUtil.h"
#include "osl/checkmate/checkmateIfCapture.h"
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

  Position8 sendoffs;
  CategoryUtilBase::findSendOff(env, sendoffs);
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    // TODO: ここで分類/確率を調べるコードを効率化したい
    // 例えば，drop moveではCaptureやPromoteはないなど
    const int max = env.limit+1;
    int diff = PieceEval::computeDiffAfterMoveForRP(*env.state, *p);

    // 取ると詰みを救済
    if (diff < 0) // 適当
    {
      if (checkmate::CheckmateIfCapture::effectiveAttack
	  (const_cast<NumEffectState&>(*env.state), *p, 0)) // XXX: evil cast
      {
	diff = CategoryUtilBase::CaptureIfCheckmateBonus; // 適当2
	if (p->capturePtype() != PTYPE_EMPTY)
	{
	  diff += eval::Ptype_Eval_Table.value(p->capturePtype())
	    + eval::Ptype_Eval_Table.value(unpromote(p->capturePtype()));
	}
	if (p->isPromote())
	  diff += abs(eval::Ptype_Eval_Table.promoteValue(p->ptypeO()));
      }
    }

    // 送り金を救済
    if (sendoffs.isMember(p->to()))
      diff = std::max(diff, (const int)CategoryUtilBase::SendOffBonus);

    const int prob = getMinProb(SubCategories(), env, *p, diff, max);
    assert(prob);
    if (prob < max)
      out.push_back(*p, prob);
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
