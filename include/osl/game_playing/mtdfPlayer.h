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
      int table_record_limit;
      int initial_limit;
      int deepening_step;
      bool verbose;
    public:
      MtdfPlayer();
      ~MtdfPlayer();

      void setDepthLimit(int limit, int initial_limit, int deepening_step);
      void setNodeLimit(int node_limit);
      void setTableLimit(int size, int record_limit);
      void setVerbose(bool verbose=true);

      void pushMove(Move m);
      void popMove();

    protected:
      template <class Searcher>
      const Move search(const GameState&, Searcher&, int);
    };

    /**
     * PieceEval を使うプレイヤ(駒得だけ)
     */
    class PlainMtdfPlayer : public MtdfPlayer
    {
    public:
      PlainMtdfPlayer();
      ~PlainMtdfPlayer();
      const Move selectBestMove(const GameState&, int seconds);
    };

    /**
     * PiecePairEval を使うもの
     */
    class PairMtdfPlayer : public MtdfPlayer
    {
    public:
      PairMtdfPlayer();
      ~PairMtdfPlayer();
      const Move selectBestMove(const GameState&, int seconds);
    };

  } // namespace game_playing
} // namespace osl

#endif /* _MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
