/* enterKing.cc
 */
#include "osl/enter_king/enterKing.h"

bool osl::enter_king::EnterKing::canDeclareWin(const NumEffectState& state)
{
  if (state.getTurn() == BLACK)
    return canDeclareWin<BLACK>(state);
  else
    return canDeclareWin<WHITE>(state);
}

template <osl::Player Turn>
bool
osl::enter_king::EnterKing::canDeclareWin(const NumEffectState& state)
{
  //手番, 持時間は省略
  assert(Turn == state.getTurn());
  const Position myKingPosition
    = state.getKingPosition(Turn);

  //王手がかかっていないか
  if ( state.hasEffectBy(alt(Turn), myKingPosition) )
    return false;

  //自玉が敵陣にいるか
  //先手なら1~3
  //後手なら7~9
  const int y = myKingPosition.y();
  const int enemyCampMin = (Turn==BLACK) ? 1 : 7;
  const int enemyCampMax = enemyCampMin + 2;

  if( (y < enemyCampMin) || (y > enemyCampMax) )
    return false;

  // 敵陣に自分の駒が10枚以上 (自玉を除いて) あるか
  // 駒の点数を勘定する.  (対象: 敵陣の駒 + 持駒)
  // 大駒を5点として, 先手は28点, 後手なら27点必要
  int countPiece = 0;
  int onEnemyCamp = -1; // 自玉の分を予め引いておく

  for (int i = enemyCampMin; i <= enemyCampMax; i++)
    for (int j=1; j<=9; j++){
      Piece pieceOnEnemyCamp = state.getPieceOnBoard(Position(j,i));
      if (pieceOnEnemyCamp.isOnBoardByOwner<Turn>()) {
	++countPiece;
	onEnemyCamp += 1 + 4 * isMajor(pieceOnEnemyCamp.ptype());
      }
    }

  if (countPiece < 11)
    return false;

  int onStand =
    5 * state.countPiecesOnStand<ROOK>(Turn)
    + 5 * state.countPiecesOnStand<BISHOP>(Turn)
    + state.countPiecesOnStand<GOLD>(Turn)
    + state.countPiecesOnStand<SILVER>(Turn)
    + state.countPiecesOnStand<KNIGHT>(Turn)
    + state.countPiecesOnStand<LANCE>(Turn)
    + state.countPiecesOnStand<PAWN>(Turn);

  if ( onEnemyCamp + onStand < 27 + (Turn==BLACK) )
    return false;

  return true;
}

namespace osl
{
  namespace enter_king
  {
    template bool osl::enter_king::EnterKing::canDeclareWin<BLACK>(const NumEffectState&);
    template bool osl::enter_king::EnterKing::canDeclareWin<WHITE>(const NumEffectState&);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
