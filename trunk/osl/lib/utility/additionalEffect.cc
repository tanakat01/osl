#include "osl/trace.h"
OSL_TRACE;

#include "osl/utility/additionalEffect.h"
#include "osl/pieceVector.h"
#include "osl/effectUtil.h"
void osl::utility::
AdditionalEffect::find(const NumEffectState& state, Position target, 
		     const PieceVector& direct_effects,
		     PieceVector& black, PieceVector& white)
{
  for (PieceVector::const_iterator p=direct_effects.begin();
       p!=direct_effects.end(); ++p)
  {
    const Position from = getPosition(*p);
    const Offset32 diff32 = positionDiff(from, target);
    const Offset step = directionTable.getShortOffsetNotKnight(diff32);
    if (! step)
      continue;
    // 利きが8方向の場合
    Piece candidate=state.nextPiece(from, step);
    if (! isPiece(candidate))
      continue;
    const Offset32 diff_reverse = positionDiff(target,getPosition(candidate));
    for (; isPiece(candidate); 
	 candidate=state.nextPiece(getPosition(candidate), step))
    {
      const EffectContent effect 
	= ptypeTable.getEffect(getPtypeO(candidate), diff_reverse);
      if (! hasEffect(effect))
	break;
      if (getOwner(candidate) == BLACK)
	black.push_back(candidate);
      else
	white.push_back(candidate);
    }
  }
  
}

void osl::utility::
AdditionalEffect::find(const NumEffectState& state, Position target, 
		     PieceVector& black, PieceVector& white)
{
  PieceVector direct_pieces;
  EffectUtil::findEffect(BLACK, state, target, direct_pieces);
  find(state, target, direct_pieces, black, white);
  
  direct_pieces.clear();
  EffectUtil::findEffect(WHITE, state, target, direct_pieces);
  find(state, target, direct_pieces, black, white);
}

void osl::utility::
AdditionalEffect::count(const NumEffectState& state, Position target,
		      int& black, int& white)
{
  PieceVector black_pieces, white_pieces;
  find(state, target, black_pieces, white_pieces);
  black = black_pieces.size();
  white = white_pieces.size();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
