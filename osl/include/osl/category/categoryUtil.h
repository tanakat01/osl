/* categoryUtil.h
 */
#ifndef _CATEGORYUTIL_H
#define _CATEGORYUTIL_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move.h"
#include "osl/container/moveVector.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/misc/loki.h"
#include <utility>

// 後で何とかする
#include "osl/eval/pieceEval.h"

namespace osl
{
  namespace category
  {
    template <class Category> 
    struct CategoryUtil
    {
    private:
      static void doNotCompile();	// not implemented;
    private:
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& env, Move m, int, Int2Type<FIXED>)
      {
	if (Category::isInCategory(env, m))
	  return std::make_pair(true, 0u);
	return std::make_pair(false,0u);
      }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move m, int piece_value, 
		Int2Type<STANDARD_TABLE>)
      {
	if (Category::isInCategory(env, m))
	  return std::make_pair(true, Category::getIndex(env,m,piece_value));
	return std::make_pair(false, 0u);
      }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move m, int piece_value, 
		Int2Type<TABLE>)
      {
	return Category::getIndexIf(env, m, piece_value);
      }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move m, int piece_value, 
		 Int2Type<SPECIAL>)
      {
	doNotCompile();
	return std::make_pair(false, 0u);
      }
    public:
      /**
       * 指手 m が Category に含まれているかどうかと，含まれている場合の
       * 表のインデックスを同時に調べる．
       * 同時に調べるのは一部のカテゴリでの計算を効率化するため
       *
       * 分類型カテゴリに使用可能
       * @param piece_value 取り返し値
       */
      static std::pair<bool,size_t> getIndexIf(const CategoryEnv& env, 
					    Move m, int piece_value)
      {
	return getIndexIf(env, m, piece_value, Int2Type<Category::probType>());
      }
    private:
      static std::pair<bool,int>
      getProbIf(const CategoryEnv& env, Move m, int piece_value,
		Int2Type<false>) // FIXED, STANDARD_TABLE, TABLE
      {
	const std::pair<bool,size_t> r = 
	  getIndexIf(env, m, piece_value);
	if (r.first)
	  return std::make_pair
	    (true, Category::probTable[r.second]);
	return std::make_pair(false,0);
      }
      static std::pair<bool,int> 
      getProbIf(const CategoryEnv& env, Move m, int piece_value, 
		Int2Type<true>)	// SPECIAL
      {
	return Category::getProbIf(env, m, piece_value);
      }
    public:
      /**
       * 指手 m が Category に含まれているかどうかと，含まれている場合の
       * 確率を同時に調べる．
       * 同時に調べるのは一部のカテゴリでの計算を効率化するため
       *
       * 分類型カテゴリに使用可能
       * @param piece_value 取り返し値
       */
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, 
					   Move m,
					   int piece_value)
      {
	return getProbIf(env, m, piece_value, 
			 Int2Type<Category::probType==SPECIAL>());
      }
    private:
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
		    Int2Type<SPECIAL>)
      {
	Category::generate(env, out);
	out.sortByProbability();
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
		    Int2Type<TABLE>)
      {
	// 今のところ getIndex を経由するよりも自分で全部作らせた方が速い
	// see AddEffect, Escape
	Category::generate(env, out);
	out.sortByProbability();
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   Int2Type<STANDARD_TABLE>)
      {
	MoveVector moves;
	Category::generate(env, moves);
	const int limit = env.limit;
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  const int diff = PieceEval::
	    computeDiffAfterMoveForRP(*env.state, *p);
	  if (diff > 0)
	  {
#if 0
	    if (env.quiet)
	    {
	      std::cerr << *env.state << *p << "\n";
	    }
#endif
	    env.quiet = false;
	  }
	  const size_t index = Category::getIndex(env, *p, diff);
	  const int moveProb = Category::probTable[index];
	  assert(p->isValid());
	  if (! Category::IsKingEscape)
	  {
	    if (moveProb <= limit) 
	      out.push_back(*p, moveProb);
	  }
	  else
	  {
	    // 玉が逃げる手は作る時は全部作らないと探索がうまく動かない
	    out.push_back(*p, std::min(moveProb, limit));
	  }
	}
	out.sortByProbability();
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   Int2Type<FIXED>)
      {
	assert(env.limit >= Category::probTable[0]);
	MoveVector moves;
	Category::generate(env, moves);
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  assert(p->isValid());
	  out.push_back(*p, Category::probTable[0]);
	}
	// no need to sort here
      }
    public:
      /**
       * カテゴリ Category に指手を生成させる
       * 
       * 生成型カテゴリに使用可能
       */
      static void generate(const CategoryEnv& env, MoveLogProbVector& out)
      {
	generate(env, out, Int2Type<Category::probType>());
      }
    private:
      static void generateWithIndex(const CategoryEnv&, MoveLogProbVector&,
				    int *, Int2Type<SPECIAL>)
      {
	doNotCompile();
      }
      static void generateWithIndex(const CategoryEnv& env, 
				    MoveLogProbVector& out, int *indices,
				    Int2Type<TABLE>)
      {
	Category::generate(env, out, indices);
	out.sortByProbability();
      }
      static void generateWithIndex(const CategoryEnv& env, 
				    MoveLogProbVector& out, int *indices,
				    Int2Type<STANDARD_TABLE>)
      {
	MoveVector moves;
	Category::generate(env, moves);
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  const int diff = PieceEval::
	    computeDiffAfterMoveForRP(*env.state, *p);
	  const size_t index = Category::getIndex(env, *p, diff);
	  const int moveProb = Category::probTable[index];
	  if (moveProb <= env.limit) 
	  {
	    *indices++ = index;
	    out.push_back(*p, moveProb);
	  }
	}
	out.sortByProbability();
      }
      static void generateWithIndex(const CategoryEnv& env, 
				    MoveLogProbVector& out, int *indices,
				    Int2Type<FIXED>)
      {
	assert(env.limit >= Category::probTable[0]);
	MoveVector moves;
	Category::generate(env, moves);
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  out.push_back(*p, Category::probTable[0]);
	  *indices++ = 0;
	}
	// no need to sort here
      }
    public:
      /**
       * カテゴリ Category に指手を生成させ，index も得る
       * 確率測定用
       * 
       * 生成型カテゴリに使用可能
       */
      static void generateWithIndex(const CategoryEnv& env, 
				    MoveLogProbVector& out, int *indices)
      {
	generateWithIndex(env, out, indices, Int2Type<Category::probType>());
      }
    };
  } // namespace category
} // namespace osl


#endif /* _CATEGORYUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
