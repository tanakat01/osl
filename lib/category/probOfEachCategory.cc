#include "osl/trace.h"
OSL_TRACE;

/* probOfEachCategory.cc
 */
#include "osl/category/probOfEachCategory.h"

osl::category::ProbOfEachCategory::
Reporter::Reporter(std::ostream& o, bool v) : os(o), verbose(v)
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
    if (verbose)
	os << name << " N/A\n";
}

/* ------------------------------------------------------------------------- */
