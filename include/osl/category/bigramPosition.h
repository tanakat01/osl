/* bigramPosition.h
 */
#ifndef _BIGRAMPOSITION_H
#define _BIGRAMPOSITION_H

#include "osl/pieceStand.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbVector.h"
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

    protected:
      int moveToIndex(osl::Move move, bool from);
      Position intToPosition(int value);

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

    struct BigramHistoryTable : public BigramTable
    {
      BigramHistoryTable(int dummy);
      void setupTable(const SimpleState& state,
		      const CategoryEnv::effect_state_t& eState,
		      const container::MoveStack& history,
		      const osl::Move keyMove);
      void generate(const CategoryEnv& env, MoveLogProbVector& out);
    private:
      osl::Move indexToMove(int value,
			    const CategoryEnv::effect_state_t& state);
      int history_length;
      static const int DECAY_VALUE = 150;
      static const int RETAIN_REALIZATION_PROBABILITY = 500;
    };

    struct BigramHistory : public TableProbabilityCategory
    {
      static BigramHistoryTable probTable;
      static const char *getName() { return "BigramHistory"; }
      static const bool firstMatchOnly = false;
      static const Move keyMove; //dummy

      static size_t getIndex(const CategoryEnv&, Move m)
      {
	return probTable.moveToIndex(keyMove, m);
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
	if (e.depth > 3 || e.depth == 0)
	  return false;
	if (!m.isNormal())
	  return false;

	return probTable.exist(keyMove, m);
      }
      static void setupTable(const SimpleState& state,
			     const CategoryEnv::effect_state_t& eState,
			     const container::MoveStack& history)
      {
	probTable.setupTable(state, eState, history, keyMove);
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out)
      {
	probTable.generate(env, out);
      }

    };
  } // namespace category
} // namespace osl

#endif /* _BIGRAMPOSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
