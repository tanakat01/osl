/* categoryFlags.cc
 */
#include "osl/category/categoryFlags.h"
#include <bitset>
#include <iostream>

std::ostream& osl::category::operator<<(std::ostream& os, CategoryFlags flag)
{
  std::bitset<64> bs(flag.data);
  return os << bs;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
