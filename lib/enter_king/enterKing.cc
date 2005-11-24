/* enterKing.cc
 */
#include "osl/enter_king/enterKing.h"

using namespace osl;
using namespace osl::effect_util;
using namespace osl::enter_king;

bool EnterKing::canDeclareWin(const HashEffectState& state){
  //手番, 持時間は省略
  const Player turn = state.getTurn();
  const Position myKingPosition
    = state.getKingPosition(turn);

  //王手がかかっていないか
  if ( state.hasEffectBy(alt(turn), myKingPosition) )
    return false;

  //自玉が敵陣にいるか
  //先手なら1~3
  //後手なら7~9
  const int y = myKingPosition.y();
  const int enemyCampMin = (turn==BLACK) ? 1 : 7;
  const int enemyCampMax = enemyCampMin + 2;

  if( (y < enemyCampMin) || (y > enemyCampMax) )
    return false;

  // 敵陣に自分の駒が10枚以上 (自玉を除いて) あるか
  int countPiece = 0;

  for (int i = enemyCampMin; i <= enemyCampMax; i++)
    for (int j=1; j<=9; j++){
      Piece pieceOnEnemyCamp = state.getPieceOnBoard(Position(j,i));
      countPiece += ((pieceOnEnemyCamp!=Piece::EMPTY())&&(pieceOnEnemyCamp.owner()==turn));
    }

  if (countPiece < 11)
    return false;

  // 駒の点数を数える。大駒を5点として、先手は28点, 後手なら27点必要
  int onBoard = -1; // 自玉の分を予め引いておく

  for (int i=1; i<=9; i++)
    for (int j=1; j<=9; j++){
      Piece pieceOnBoard = state.getPieceOnBoard(Position(j,i));
      if ( (pieceOnBoard!=Piece::EMPTY()) && (pieceOnBoard.owner()==turn) )
	onBoard += 1 + 4 * ( (pieceOnBoard.ptype()==ROOK) || 
			     (pieceOnBoard.ptype()==PROOK) || 
			     (pieceOnBoard.ptype()==BISHOP) || 
			     (pieceOnBoard.ptype()==PBISHOP) );
    }

  int onStand =
      5 * state.countPiecesOnStand(turn, ROOK)
    + 5 * state.countPiecesOnStand(turn, BISHOP)
    + state.countPiecesOnStand(turn, GOLD)
    + state.countPiecesOnStand(turn, SILVER)
    + state.countPiecesOnStand(turn, KNIGHT)
    + state.countPiecesOnStand(turn, LANCE)
    + state.countPiecesOnStand(turn, PAWN);

  if ( onBoard + onStand < 27 + (turn==BLACK) )
    return false;

  return true;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
