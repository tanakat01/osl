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
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * PiecePairEval を使うもの
     */
    class PairMtdfPlayer : public SearchPlayer
    {
    public:
      PairMtdfPlayer();
      ~PairMtdfPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * ProgressEval を使うもの
     */
    class ProgressMtdfPlayer : public SearchPlayer
    {
    public:
      ProgressMtdfPlayer();
      ~ProgressMtdfPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * EachPlayerProgressEval を使うもの
     */
    class EachPlayerProgressMtdfPlayer : public SearchPlayer
    {
    public:
      EachPlayerProgressMtdfPlayer();
      ~EachPlayerProgressMtdfPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
