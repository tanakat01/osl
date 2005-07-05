/* ntesukiMove.cc
 */
#include "osl/ntesuki/ntesukiMove.h"
#include <iostream>

std::ostream& osl::ntesuki::
operator<<(std::ostream& os, const osl::ntesuki::NtesukiMove& move)
{
  return os << move.getMove() << "(" << move.isCheck() << "," << move.flags << ")";
}
