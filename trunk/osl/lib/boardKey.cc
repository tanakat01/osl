#include "osl/trace.h"
OSL_TRACE;

#include "osl/boardKey.tcc"

template struct osl::GeneralBoardKey<unsigned int,4>;
template struct osl::GeneralBoardKey<unsigned long long,2>;

template struct osl::GeneralSignatureBoardKey<osl::BoardKey32>;
template struct osl::GeneralSignatureBoardKey<osl::BoardKey64>;

template struct osl::GeneralHashKey<osl::SignatureKey32>;
template struct osl::GeneralHashKey<osl::SignatureKey64>;


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
