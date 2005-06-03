#include "osl/hash/boardKey.tcc"

template struct osl::hash::GeneralBoardKey<unsigned int,4>;
template struct osl::hash::GeneralBoardKey<unsigned long long,2>;
template struct osl::hash::GeneralSignatureBoardKey<osl::hash::BoardKey32>;
template struct osl::hash::GeneralSignatureBoardKey<osl::hash::BoardKey64>;
template struct osl::hash::GeneralHashKey<osl::hash::SignatureKey32>;
template struct osl::hash::GeneralHashKey<osl::hash::SignatureKey64>;


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
