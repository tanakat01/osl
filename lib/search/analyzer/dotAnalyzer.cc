#include "osl/trace.h"
OSL_TRACE;

/* dotAnalyzer.cc
 */
#include "osl/search/analyzer/dotAnalyzer.h"
#include "osl/search/analyzer/dotWriter.h"

osl::search::analyzer::DotAnalyzer::
DotAnalyzer(const SimpleHashTable& t, std::ostream& os)
    : table(t), writer(new DotWriter(os))
{
}

osl::search::analyzer::DotAnalyzer::
~DotAnalyzer()
{
}

void osl::search::analyzer::DotAnalyzer::
resetWriter(LogWriter *new_writer)
{
  writer.reset(new_writer);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
