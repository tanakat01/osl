/* effect5x3d.cc
 */
#include "osl/progress/effect5x3d.h"
#include "osl/progress/effect5x3Table.h"

int osl::progress::
Effect5x3d::makeProgress(Player defense, const NumEffectState& state,
			 Position king)
{
  
  const Position center = Centering5x3::adjustCenter(king);

  const int min_x = center.x() - 2;
  const int max_x = center.x() + 2;
  const int min_y = center.y() - 1;
  const int max_y = center.y() + 1;

  // Íø¤­
  int sum_effect = 0;

  for (int x=min_x; x<=max_x; ++x)
    {
      for (int y=min_y; y<=max_y; ++y)
	{
	  const Position target(x,y);
	  sum_effect += (state.countEffect(defense, target) * 16);
	  sum_effect -= (state.countEffect(defense, target) *
			 std::abs(king.x() - x));
	}
    }

  return sum_effect / 2;
}

void osl::progress::
Effect5x3d::update(const NumEffectState& new_state, Move last_move)
{
  progresses[playerToIndex(BLACK)]=makeProgress(BLACK,new_state,new_state.getKingPosition<BLACK>());
  progresses[playerToIndex(WHITE)]=makeProgress(WHITE,new_state,new_state.getKingPosition<WHITE>());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
