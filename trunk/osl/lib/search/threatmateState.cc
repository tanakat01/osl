/* threatmateState.cc
 */
#include "osl/search/threatmateState.h"

const osl::CArray<osl::search::ThreatmateState::Status,5*2> 
osl::search::ThreatmateState::transition = {{
  /*UNKNOWN*/ UNKNOWN, UNKNOWN,
  /*THREATMATE*/ MAY_HAVE_CHECKMATE, CHECK_AFTER_THREATMATE,
  /*MAYBE_THREATMATE*/ MAY_HAVE_CHECKMATE, CHECK_AFTER_THREATMATE,
  /*CHECK_AFTER_THREATMATE*/ MAYBE_THREATMATE, UNKNOWN,
  /*MAY_HAVE_CHECKMATE*/ UNKNOWN, UNKNOWN,
}};

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
