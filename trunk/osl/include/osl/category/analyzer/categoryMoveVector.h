// categoryMoveVector.h
#ifndef CATEGORYMOVEVECTOR_H
#define CATEGORYMOVEVECTOR_H

#include "osl/category/categoryEnv.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/stl/slist.h"
#include <string>

namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      struct CategoryMoves
      {
	MoveLogProbVector moves;
	std::string category;

	CategoryMoves(const MoveLogProbVector&, const std::string&);
	~CategoryMoves();
      };
      class CategoryMoveVector
	: public osl::slist<CategoryMoves>
      {
      public:
	CategoryMoveVector();
	~CategoryMoveVector();	
      };
    } // namespace analyzer
  } // namespace category
} // namespace osl

#endif /* CATEGORYMOVEVECTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
