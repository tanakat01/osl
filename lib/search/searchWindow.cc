/* searchWindow.cc
 */
#include "osl/search/searchWindow.h"
#include <iostream>

void osl::search::
AlphaBetaWindow::dump() const
{
  std::cerr << "[" << alpha() << ", "<< beta() << "]";
}

void osl::search::
NullWindow::dump() const
{
  std::cerr << "[" << alpha() << ", "<< beta() << "]";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
