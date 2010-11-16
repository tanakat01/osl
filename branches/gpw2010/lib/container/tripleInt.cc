/* tripleInt.cc
 */
#include "osl/container/tripleInt.h"
#include <iostream>

#ifndef MINIMAL
std::ostream& osl::container::operator<<(std::ostream& os,TripleInt const& ti)
{
  return os << "[" << ti[0] << "," << ti[1] << "," << ti[2] << "]";
}
#endif


