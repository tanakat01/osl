/* treePredictor.cc
 */
#include "osl/threatmate/treePredictor.h"

bool osl::threatmate::TreePredictor::predict(const NumEffectState& state, 
					       const Move move){
  const Player turn = alt(state.getTurn());
  osl::progress::ml::NewProgress tprogress(state);
  const int progress = (tprogress.progressAttack(alt(turn)).value());

  if (Neighboring8Direct::hasEffect(state, newPtypeO(turn, move.ptype()), move.to(), state.getKingPosition(alt(turn)))){
    King8Info K = state.king8Info(alt(turn));
    if ((progress < 5) &&
	(! misc::BitOp::countBit(K.moveCandidate()) )&&
	(! misc::BitOp::countBit(K.dropCandidate()) ))
      return false;
    else
      return true;
  }
  if (progress > 5 ) {
    if (! isPiece( move.capturePtype() ) )
      return false;
    if ( isMajor(move.capturePtype())    ||
	 (move.capturePtype() == SILVER) ||
	 (move.capturePtype() == PSILVER)||
	 (move.capturePtype() == GOLD) )
      return true;
  }
  return false;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
