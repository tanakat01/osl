/* testProgress.h */
#ifndef PROGRESS_EXPERIMENTAL_TEST_PROGRESS_H
#define PROGRESS_EXPERIMENTAL_TEST_PROGRESS_H

#include "osl/state/numEffectState.h"
#include "osl/progress/progress16.h"
#include "osl/centering5x3.h"
#include "osl/misc/carray.h"
namespace osl
{
  namespace progress
  {
    namespace experimental
    {
      struct TestProgress
      {
      private:
	static bool initialized_flag;
	static CArray<int, 25> effect_weight;
	static CArray<int, Piece::SIZE> stand_weight;
	static int max_progress;
	CArray<int, 2> progresses, stand_progresses;
	template <Player P>
	static int progressOne(const NumEffectState &state);
	template <Player P>
	static int index(Position king, Position target);
      public:
	TestProgress(const NumEffectState &state);
	int progress() const
	{
	  return
	    std::max(std::min(progresses[0] + progresses[1] +
			      stand_progresses[0] + stand_progresses[1],
			      max_progress-1), 0);
	}
	static int maxProgress() { return max_progress; }
	void update(const NumEffectState &new_state, Move last_move);
	const Progress16 progress16() const
	{
	  return Progress16(16 * progress() / maxProgress());
	}
	const Progress16 progress16(Player p) const
	{
	  assert(maxProgress() > 0);
	  return Progress16(16 *
			    std::max(std::min(
				       progresses[playerToIndex(alt(p))] +
				       stand_progresses[playerToIndex(alt(p))],
				       max_progress - 1), 0)
			    / maxProgress());
	}
	static bool initialized()
	{
	  return initialized_flag;
	}
	static bool setUp(const char *filename);
	static bool setUp();
      };
    }
  }
}

#endif // PROGRESS_EXPERIMENTAL_TEST_PROGRESS_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
