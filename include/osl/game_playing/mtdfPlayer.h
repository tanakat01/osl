/* mtdfPlayer.h
 */
#ifndef GAMEPLAYING_MTDFPLAYER_H
#define GAMEPLAYING_MTDFPLAYER_H

#include "osl/game_playing/computerPlayer.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  namespace search
  {
    class SearchRecorder;
    class SimpleHashTable;
  }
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
      boost::scoped_ptr<search::SimpleHashTable> table_ptr;
      boost::scoped_ptr<search::SearchRecorder> recorder_ptr;
    public:
      MtdfPlayer();
      ~MtdfPlayer();

      void setDepthLimit(int limit, int initial_limit, int deepening_step);
      void setNodeLimit(int node_limit);
      void setTableLimit(int size, int record_limit);
      void setVerbose(bool verbose=true);
      /** 所有権移転 */
      void resetRecorder(search::SearchRecorder *new_recorder);

      void pushMove(Move m);
      void popMove();

      const search::SimpleHashTable* table() const { return table_ptr.get(); }
      const search::SearchRecorder& recorder() const { return *recorder_ptr; }
    protected:
      void setUpTable(const GameState&, int black_win, int draw, int white_win);
      template <class Searcher>
      const Move searchWithSecondsForThisMove(const GameState&, Searcher&, int);
      template <class Searcher>
      const Move searchWithTotalTimeLeft(const GameState&, Searcher&, int);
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

#endif /* GAMEPLAYING_MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
