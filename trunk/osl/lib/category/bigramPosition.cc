/* bigramPosition.cc
 */
#include "osl/category/bigramPosition.h"
#include "osl/category/bigramPosition.tcc"
#include <fstream>
#include <stdexcept>

namespace osl
{
  namespace category
  {
    BigramTable BigramPosition::probTable(OSL_HOME, "prev");
    BigramTable SamePlayerBigramPosition::probTable(OSL_HOME, "prev-prev");
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
