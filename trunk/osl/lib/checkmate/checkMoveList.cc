#include "osl/trace.h"
OSL_TRACE;

/* checkMoveList.cc
 */
#include "osl/checkmate/checkMoveList.h"
#include <iostream>

std::ostream& osl::checkmate::
operator<<(std::ostream& os, const CheckMoveList& l)
{
    for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
    {
	os << p->move << " ";
    }
    return os << "\n";
}

/* ------------------------------------------------------------------------- */
