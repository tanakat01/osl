/* liberty8Table.h
 */
#ifndef _LIBERTY8TABLE_H
#define _LIBERTY8TABLE_H
#include "osl/carray.h"
#include "osl/board.h"
#include "osl/ptype.h"
#include "osl/nearMask.h"
namespace osl{
  class Liberty8Table{
    /**
     * 利きがあるところは0でそうでないところは1とする
     */
    CArray<unsigned char,OFFSET32_SIZE> shortMask[PTYPE_SIZE];
  public:
    Liberty8Table();
    template<Player P>
    NearMask getShortMask(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return static_cast<NearMask>(shortMask[ptype][static_cast<int>(offset32)-OFFSET32_MIN]);
    }
  };
  extern Liberty8Table liberty8Table;
}
#endif /* _LIBERTY8TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

