#include "osl/trace.h"
OSL_TRACE;

#include "osl/moveStack.h"
#include <iostream>

osl::MoveStack::MoveStack()
{
  clear();
}

void osl::MoveStack::clear()
{
  data.clear(); 
  data.push_back(MOVE_INVALID);
}

void osl::MoveStack::dump() const
{
  std::cerr << "move stack";
  for (MoveVector::const_iterator p=data.begin(); p!=data.end(); ++p)
  {
    std::cerr << " " << *p;
  }
  std::cerr << "\n";
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
