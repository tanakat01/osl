/* mtdfPlayer.h
 */
#ifndef _MTDFPLAYER_H
#define _MTDFPLAYER_H

#include "osl/game_playing/computerPlayer.h"
namespace osl
{
  namespace game_playing
  {

    /**
     * PlainMtdfPlayer と PairMtdfPlayer の共通部分
     */
    class MtdfPlayer : public ComputerPlayer
    {
    protected:
      int limit;
      int node_limit;
      int table_size;
    public:
      MtdfPlayer();
      ~MtdfPlayer();
      void pushMove(Move m);
      void popMove();
    };

    /**
     * PieceEval を使うプレイヤ(駒得だけ)
     */
    class PlainMtdfPlayer : public MtdfPlayer
    {
    public:
      PlainMtdfPlayer();
      ~PlainMtdfPlayer();
      const Move selectBestMove(const GameState&);
    };

    /**
     * PiecePairEval を使うもの
     */
    class PairMtdfPlayer : public MtdfPlayer
    {
    public:
      PairMtdfPlayer();
      ~PairMtdfPlayer();
      const Move selectBestMove(const GameState&);
    };

  } // namespace game_playing
} // namespace osl

#endif /* _MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
