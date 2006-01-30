/* mtdfPlayer.h
 */
#ifndef GAMEPLAYING_MTDFPLAYER_H
#define GAMEPLAYING_MTDFPLAYER_H

#include "osl/game_playing/searchPlayer.h"

namespace osl
{
  namespace game_playing
  {
    /**
     * PieceEval を使うプレイヤ(駒得だけ)
     */
    class PlainMtdfPlayer : public SearchPlayer
    {
    public:
      PlainMtdfPlayer();
      ~PlainMtdfPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };

    /**
     * ProgressEval を使うもの
     */
    class ProgressMtdfPlayer : public SearchPlayer
    {
    public:
      ProgressMtdfPlayer();
      ~ProgressMtdfPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };
#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
    /**
     * EachPlayerAttackDefense を使うもの
     */
    class EachPlayerProgressMtdfPlayer : public SearchPlayer
    {
    public:
      EachPlayerProgressMtdfPlayer();
      ~EachPlayerProgressMtdfPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };
#endif /* USE_EACH_PLAYER_PROGRESS_PLAYER */
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
