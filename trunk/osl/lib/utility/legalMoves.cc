#include "osl/trace.h"
OSL_TRACE;

/* legalMoves.cc
 */
#include "osl/utility/legalMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/escape.h"
#include "osl/moveVector.h"
#include "osl/effectUtil.h"

void osl::utility::
LegalMoves::generate(const NumEffectState& state, MoveVector& moves)
{
  if (EffectUtil::isKingInCheck(state.getTurn(), state))
  {
    // 王手がかかっている時は防ぐ手のみを生成
    GenerateEscapeKing::generate(state, moves);
  }
  else
  {
    // そうでなければ全ての手を生成
    MoveVector all_moves;
    GenerateAllMoves::generate(state.getTurn(), state, all_moves);
    // この指手は，玉の素抜きがあったり，打歩詰の可能性があるので
    // 確認が必要
    using namespace osl::move_classifier;
    for (unsigned int i=0; i<all_moves.size(); ++i)
    {
      const Move m = all_moves[i];
      if (isOffBoard(getFrom(m))
	  || PlayerMoveAdaptor<SafeMove>::isMember(state, m))
      {
	if (! PlayerMoveAdaptor<PawnDropCheckmate>::isMember(state, m))
	{
	  moves.push_back(m);
	}
      }
    }
  }
}

