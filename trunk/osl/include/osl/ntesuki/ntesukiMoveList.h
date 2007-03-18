/* ntesukiMoveList.h
 */
#ifndef _NTESUKI_MOVELIST_H
#define _NTESUKI_MOVELIST_H

#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/state/numEffectState.h"
#include "osl/container/moveVector.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check_.h"
#include "osl/stl/vector.h"
#include <cassert>
#include <algorithm>
#include <iterator>
#include <iosfwd>

namespace osl
{
  namespace ntesuki
  {
    // TODO: 自作すべき
    typedef vector<NtesukiMove> NtesukiMoveListBase;
    /** 
     * 詰将棋で使う指手
     */
    class NtesukiMoveList : public NtesukiMoveListBase
    {
    public:
      NtesukiMoveList()
      {
      }

      NtesukiMoveList(const NumEffectState& state,
		      const osl::MoveVector& mv)
      {
	ntesuki_assert(empty());
	reserve(mv.size());
	for (size_t i = 0; i < mv.size(); ++i)
	{
	  NtesukiMove move(mv[i]);
	  if (move_classifier::PlayerMoveAdaptor<move_classifier::Check>::isMember(state, mv[i]))
	    move.setCheck();
	  push_back(move);
	}
      }
    };

    std::ostream& operator<<(std::ostream&, const NtesukiMoveList&);
  } // namespace ntesukimate
} // namespace osl

#endif /* _NTESUKI_MOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
