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
#include "osl/stl/vector.h"

#include <boost/scoped_ptr.hpp>
#include <map>

namespace osl
{
  namespace category
  {
    struct BigramHelper
    {
      BigramHelper();
      int moveToIndex(osl::Move move, osl::Player player);
      osl::Move indexToMove(int value,
			    const CategoryEnv::effect_state_t& state);
    private:
      int pieceMap[osl::PTYPE_SIZE];
      int moveToIndex(osl::Move move, bool from);
    };

    struct BigramTable
    {
      typedef std::map<int,osl::stl::vector<std::pair<int, int> > > map_t;
      BigramTable();
      BigramTable(const char *oslHome, const char *name);
      void init(const char *filename);
      void generate(const CategoryEnv& env, MoveLogProbVector& out,
		    int back);

    private:
      boost::scoped_ptr<map_t> table;
      int min;
    };

    struct BigramPosition : public SpecialProbabilityCategory
    {
      static BigramTable probTable;
      static const char *getName() { return "BigramPosition"; }
      static const bool firstMatchOnly = false;
      static int minProb() { return 10; }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out) {
	probTable.generate(env, out, 1);
      }
    };

    struct SamePlayerBigramPosition : public SpecialProbabilityCategory
    {
      static BigramTable probTable;
      static const char *getName() { return "SamePlayerBigramPosition"; }
      static const bool firstMatchOnly = false;
      static int minProb() { return 10; }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out) {
	probTable.generate(env, out, 2);
      }
    };

    struct BigramHistoryTable
    {
      typedef std::map<int,int> map_t;
      BigramHistoryTable(int dummy);
      void setupTable(const SimpleState& state,
		      const CategoryEnv::effect_state_t& eState,
		      const container::MoveStack& history);
      void generate(const CategoryEnv& env, MoveLogProbVector& out);
    private:
      boost::scoped_ptr<map_t> table;
      static const int DECAY_VALUE = 150;
      static const int RETAIN_REALIZATION_PROBABILITY = 500;
    };

    struct BigramHistory : public SpecialProbabilityCategory
    {
      static BigramHistoryTable probTable;
      static const char *getName() { return "BigramHistory"; }
      static const bool firstMatchOnly = false;
      static int minProb() { return 150; }

      static void setupTable(const SimpleState& state,
			     const CategoryEnv::effect_state_t& eState,
			     const container::MoveStack& history)
      {
	probTable.setupTable(state, eState, history);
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
