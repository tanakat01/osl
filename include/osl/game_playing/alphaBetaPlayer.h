/* alphaBetaPlayer.h
 */
#ifndef GAMEPLAYING_ALPHABETAPLAYER_H
#define GAMEPLAYING_ALPHABETAPLAYER_H

#include "osl/game_playing/searchPlayer.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  namespace game_playing
  {
    /**
     * PieceEval を使うプレイヤ(駒得だけ)
     */
    class PlainAlphaBetaPlayer : public SearchPlayer
    {
    public:
      PlainAlphaBetaPlayer();
      ~PlainAlphaBetaPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };

    /**
     * ProgressEval を使うもの
     */
    class ProgressAlphaBetaPlayer : public SearchPlayer
    {
    public:
      ProgressAlphaBetaPlayer();
      ~ProgressAlphaBetaPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };

#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
    /**
     * EachPlayerAttackDefense を使うもの
     */
    class EachPlayerProgressAlphaBetaPlayer : public SearchPlayer
    {
    public:
      EachPlayerProgressAlphaBetaPlayer();
      ~EachPlayerProgressAlphaBetaPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };
#endif /* USE_EACH_PLAYER_PROGRESS_PLAYER */

    class AlphaBeta2Player : public SearchPlayer
    {
    public:
      AlphaBeta2Player();
      ~AlphaBeta2Player();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_ALPHABETAPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
