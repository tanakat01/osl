/* pieceStand.cc
 */
#include "osl/pieceStand.h"
#include <boost/static_assert.hpp>
#include <values.h>

namespace osl
{
  BOOST_STATIC_ASSERT(sizeof(unsigned int)*CHARBITS>=32);

  CArray<unsigned char,PTYPE_MAX+1> PieceStand::shift =
  {{
    0,0,0,0,0,0,0,0,
    28, 24, 18, 14, 10, 6, 3, 0,
  }};
  CArray<unsigned char,PTYPE_MAX+1> PieceStand::width =
  {{
    0,0,0,0,0,0,0,0,
    2, 3, 5, 3, 3, 3, 2, 2
  }};
  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
