#include "osl/boardKey.tcc"

template struct osl::GeneralBoardKey<unsigned int,4>;
template struct osl::GeneralBoardKey<unsigned long long,2>;

template struct osl::GeneralSignatureBoardKey<BoardKey32>;
template struct osl::GeneralSignatureBoardKey<BoardKey64>;

template struct osl::GeneralHashKey<SignatureKey32>;
template struct osl::GeneralHashKey<SignatureKey64>;


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
