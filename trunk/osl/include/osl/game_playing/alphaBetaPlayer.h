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
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * PiecePairEval を使うもの
     */
    class PairAlphaBetaPlayer : public SearchPlayer
    {
    public:
      PairAlphaBetaPlayer();
      ~PairAlphaBetaPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * ProgressEval を使うもの
     */
    class ProgressAlphaBetaPlayer : public SearchPlayer
    {
    public:
      ProgressAlphaBetaPlayer();
      ~ProgressAlphaBetaPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };

    /**
     * EachPlayerProgressEval を使うもの
     */
    class EachPlayerProgressAlphaBetaPlayer : public SearchPlayer
    {
    public:
      EachPlayerProgressAlphaBetaPlayer();
      ~EachPlayerProgressAlphaBetaPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_ALPHABETAPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
