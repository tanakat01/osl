/* random_play.cc
 */
#include "osl/numEffectState.h"
#include "osl/effectUtil.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/moveVector.h"
#include "osl/record/csa.h"
#include <boost/random/mersenne_twister.hpp>
// #include <boost/random/uniform_int.hpp>
#include <string>
#include <sys/time.h>
using namespace osl;

/**
 * @file ランダムプレイヤ
 */

void getAllMoves(const NumEffectState& state, MoveVector& moves)
{
  if (EffectUtil::isKingInCheck(state.getTurn(), state))
  {
    // 王手がかかっている時は防ぐ手のみを生成
    GenerateEscapeKing::generate(state, moves);
    std::cout << moves;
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

void showState(const NumEffectState& state)
{
  std::cout << state << std::endl;
#if 0
  KanjiPrint printer(std::cout);
  printer.print(state);
#endif
}

/**
 * ランダムに選ぶ
 */
Move selectMove(const NumEffectState& state, const MoveVector& moves)
{
  static boost::mt11213b generator(random());
  return moves[generator() % moves.size()];
#if 0
  boost::uniform_int<boost::mt11213b> random(generator, 0, moves.size());
  return moves[random()];
#endif
}

/**
 * 指した後，王が取られたら負け
 */
bool isMated(const NumEffectState& state)
{ 
  return EffectUtil::isKingInCheck(alt(state.getTurn()), state);
}

int main()
{
  srandom(time(0));

  NumEffectState state((SimpleState(HIRATE)));
  std::string line;
  while (true)
  {
    // 自分の手を指す
    MoveVector moves;
    getAllMoves(state, moves);
    if (moves.empty())
    {
      std::cerr << "make masita\n";
      break;
    }
    const Move my_move = selectMove(state, moves);
    assert(state.isValidMove(my_move));
    state.doMove(my_move);

    showState(state);
    csaShow(std::cout, my_move);
    std::cout << "\n";

    if (isMated(state))
    {
      std::cerr << "checkmate!";
      break;
    }

    // 相手の指手を読みこむ
    if (! std::getline(std::cin, line))
      break;

    const Move op_move=record::csaStrToMove(line, state);
    if (! state.isValidMove(op_move))
      break;
    
    state.doMove(op_move);

    showState(state);
    csaShow(std::cout, op_move);
    std::cout << "\n";
  } 
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
