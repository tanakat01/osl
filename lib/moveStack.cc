#include "osl/moveStack.h"

osl::MoveStack::MoveStack()
{
    clear();
}

void osl::MoveStack::clear()
{
    data.clear(); 
    data.push_back(MOVE_INVALID);
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
