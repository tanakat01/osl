/* liberty8.cc
 */

#include "osl/liberty8.h"
#include "osl/simpleState.h"
#include <iomanip>
namespace osl{
  template<Player P>
  std::ostream& operator<<(std::ostream& os,Liberty8<P> const& liberty){
    return os << "0x" << std::setbase(16) << liberty.getMask().uintValue()
	      << std::setbase(10);
  }
  template std::ostream& operator<<(std::ostream& os,Liberty8<BLACK> const& liberty);
  template std::ostream& operator<<(std::ostream& os,Liberty8<WHITE> const& liberty);

  template class Liberty8<BLACK>;
  template class Liberty8<WHITE>;
  template Liberty8<BLACK>::Liberty8(SimpleState const&,Position);
  template Liberty8<WHITE>::Liberty8(SimpleState const&,Position);

}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
