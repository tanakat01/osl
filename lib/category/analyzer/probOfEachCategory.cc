/* probOfEachCategory.cc
 */
#include "osl/category/analyzer/probOfEachCategory.h"

osl::category::analyzer::ProbOfEachCategory::
Reporter::Reporter(std::ostream& o, bool v) : os(o), verbose(v)
{
}

void osl::category::analyzer::ProbOfEachCategory::
Reporter::found(const char *name, int prob)
{
  os << name << " " << prob << "\n";
}
void osl::category::analyzer::ProbOfEachCategory::
Reporter::notFound(const char *name)
{
  if (verbose)
    os << name << " N/A\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
