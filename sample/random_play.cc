/* random_play.cc
 */
#include "osl/numEffectState.h"
#include "osl/effectUtil.h"
#include "osl/moveVector.h"
#include "osl/applyMove.h"
#include "osl/record/csa.h"
#include "osl/utility/legalMoves.h"
#include <boost/random/mersenne_twister.hpp>
// #include <boost/random/uniform_int.hpp>
#include <string>
#include <sys/time.h>
using namespace osl;

/**
 * @file ランダムプレイヤ
 */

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
    utility::LegalMoves::generate(state, moves);
    if (moves.empty())
    {
      std::cerr << "make masita\n";
      break;
    }
    const Move my_move = selectMove(state, moves);
    assert(state.isValidMove(my_move));
    ApplyMoveOfTurn::doMove(state, my_move);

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

    const Move op_move=record::csa::strToMove(line, state);
    if (! state.isValidMove(op_move))
      break;
    
    ApplyMoveOfTurn::doMove(state, op_move);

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
