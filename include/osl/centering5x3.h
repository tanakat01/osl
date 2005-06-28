/* centering5x3.h
 */
#ifndef _CENTERING5X3_H
#define _CENTERING5X3_H

#include "osl/position.h"
#include "osl/misc/carray.h"

namespace osl
{
  /**
   * 5x3が盤上におさまるように中心を調整
   */
  struct Centering5x3
  {
    struct Table 
    {
      CArray<Position,Position::SIZE> centers;
      Table();
    };
    static const Position adjustCenterNaive(Position);
    static const Table table;
    static const Position adjustCenter(Position src)
    {
      return table.centers[src.index()];
    }
  };

} // namespace osl

#endif /* _CENTERING5X3_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
