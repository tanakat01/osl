/* probOfEachCategory.cc
 */
#include "osl/category/probOfEachCategory.h"

osl::category::ProbOfEachCategory::
Reporter::Reporter(std::ostream& o) : os(o)
{
}

void osl::category::ProbOfEachCategory::
Reporter::found(const char *name, int prob)
{
    os << name << " " << prob << "\n";
}
void osl::category::ProbOfEachCategory::
Reporter::notFound(const char *name)
{
    os << name << " N/A\n";
}

/* ------------------------------------------------------------------------- */
