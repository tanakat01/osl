/* bigramPosition.h
 */
#ifndef _BIGRAMPOSITION_H
#define _BIGRAMPOSITION_H

#include "osl/pieceStand.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/container/moveStack.h"
#include "osl/misc/carray.h"

#include <boost/scoped_ptr.hpp>
#include <map>

namespace osl
{
  namespace category
  {
    struct BigramTable
    {
      typedef std::map<int,int> map_t;
      BigramTable();
      BigramTable(const char *oslHome, const char *name);
      void init(const char *filename);
      bool exist(osl::Move move1, osl::Move move2);
      int moveToIndex(osl::Move move1, osl::Move move2);
      int operator[](int i) const 
      {
	return (*table)[i];
      }
      int minProb() const { return min; }

    private:
      int moveToIndex(osl::Move move, bool from);

      int pieceMap[osl::PTYPE_SIZE];
      boost::scoped_ptr<map_t> table;
      int min;
    };

    struct BigramPosition : public TableProbabilityCategory
    {
      static BigramTable probTable;
      static const char *getName() { return "BigramPosition"; }
      static const bool firstMatchOnly = false;
      static size_t getIndex(const CategoryEnv& e, Move m)
      {
	return probTable.moveToIndex(e.history->lastMove(), m);
      }
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& e, Move m, int /*piece_value*/)
      {
	if (!isInCategory(e, m))
	  return std::make_pair(false, 0u);
	return std::make_pair(true, getIndex(e,m));
      }
      static bool isInCategory(const CategoryEnv& e, Move m)
      {
	if (!e.history->lastMove().isNormal() || !m.isNormal())
	  return false;

	return probTable.exist(e.history->lastMove(), m);
      }
    };

    struct SamePlayerBigramPosition : public TableProbabilityCategory
    {
      static BigramTable probTable;
      static const char *getName() { return "SamePlayerBigramPosition"; }
      static const bool firstMatchOnly = false;
      static size_t getIndex(const CategoryEnv& e, Move m)
      {
	return probTable.moveToIndex(e.history->lastMove(2), m);
      }
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& e, Move m, int /*piece_value*/)
      {
	if (!isInCategory(e, m))
	  return std::make_pair(false, 0u);
	return std::make_pair(true, getIndex(e,m));
      }
      static bool isInCategory(const CategoryEnv& e, Move m)
      {
	if (!e.history->lastMove(2).isNormal() || !m.isNormal())
	  return false;

	return probTable.exist(e.history->lastMove(2), m);
      }
    };
  } // namespace category
} // namespace osl

#endif /* _BIGRAMPOSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
