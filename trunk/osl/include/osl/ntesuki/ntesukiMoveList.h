/* ntesukiMoveList.h
 */
#ifndef _NTESUKI_MOVELIST_H
#define _NTESUKI_MOVELIST_H

#include "osl/ntesuki/ntesukiMove.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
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

      NtesukiMoveList(const osl::MoveVector& mv)
      {
	ntesuki_assert(empty());
	reserve(mv.size());
	for (size_t i = 0; i < mv.size(); ++i)
	{
	  push_back(NtesukiMove(mv[i]));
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
