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
     * CompositEval を使うもの
     */
    class CompositAlphaBetaPlayer : public SearchPlayer
    {
    public:
      CompositAlphaBetaPlayer();
      ~CompositAlphaBetaPlayer();
      const Move searchWithSecondsForThisMove(const GameState&, int seconds);
    };
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_ALPHABETAPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
