/* categoryConcept.h
 */
#ifndef _CATEGORYCONCEPT_H
#define _CATEGORYCONCEPT_H
#include <boost/concept_check.hpp>

namespace osl
{
  namespace category
  {
    /**
     * Category の制約
     */
    template <class T>
    struct CategoryConcept
    {
      void constraints() 
      {
	const char *name = T::getName();
	boost::ignore_unused_variable_warning(name);
	const int type = T::probType;
	boost::ignore_unused_variable_warning(type);
#if 0
	// どうやって存在をチェックするか難しい
	void (T::*generate)(const MockState&, int, MoveLogProbVector&)
	  = &T::generate;
#endif
      }
      // constraints で使う変数は constraints() の外で宣言する習慣である
      // 中で宣言すると default constructor の存在を強制することになるため。
      // MockState mockState;
    };
  }
} // namespace osl


#endif /* _CATEGORYCONCEPT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
