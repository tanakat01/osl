/* random_play.cc
 */
#include "osl/numEffectState.h"
#include "osl/eval/openMidEndingEval.h"
#include "osl/csa.h"
#include <string>
#include <iostream>
#include <random>
#include <sys/time.h>
using namespace osl;

/**
 * @file 一手読み
 */

void showState(const NumEffectState& state)
{
  std::cout << state << std::endl;
#if 0
  KanjiPrint printer(std::cout);
  printer.print(state);
#endif
}

/** 先手有利なほど正に大きな数を, 後手有利なほど負に大きな数を返す */
int evaluate(const NumEffectState& state) 
{
  OpenMidEndingEval e(state);
  return e.value();
}

Move selectMove(const NumEffectState& original, const MoveVector& moves)
{
  /** 先手+1, 後手-1 */
  const int sgn = sign(original.turn());
  int best_value = 0;
  Move best_move;
  for (auto move: moves) {
    NumEffectState state = original;
    state.makeMove(move);
    int value = evaluate(state);
    if (best_move == Move() || best_value < value) {
      best_move = move;
      best_value = value;
    }
  }
  return best_move;
}

/**
 * 指した後，王が取られたら負け
 */
bool isMated(const NumEffectState& state)
{ 
  return state.inCheck(alt(state.turn()));
}

int main()
{
  OslConfig::setUp();
  NumEffectState state;
  std::string line;
  while (true)
  {
    // 自分の手を指す
    MoveVector moves;
    state.generateLegal(moves);
    if (moves.empty())
    {
      std::cerr << "make masita\n";
      break;
    }
    const Move my_move = selectMove(state, moves);
    assert(state.isValidMove(my_move));
    state.makeMove(my_move);

    showState(state);
    std::cout << csa::show(my_move) << "\n";

    if (isMated(state))
    {
      std::cerr << "checkmate!";
      break;
    }

    // 相手の指手を読みこむ
    if (! std::getline(std::cin, line))
      break;

    const Move op_move=csa::strToMove(line, state);
    if (! state.isValidMove(op_move))
      break;
    
    state.makeMove(op_move);

    showState(state);
    std::cout << csa::show(op_move) << "\n";
  } 
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
