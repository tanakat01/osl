/* ntesukiList.cc
 */
#include "osl/ntesuki/ntesukiMoveList.h"
#include <iostream>

std::ostream& osl::ntesuki::
operator<<(std::ostream& os, const NtesukiMoveList& l)
{
  for (NtesukiMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    os << (*p) << " ";
  }
  return os << "\n";
}

