/* computerPlayer.h
 */
#ifndef _COMPUTERPLAYER_H
#define _COMPUTERPLAYER_H

#include "osl/move.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace record
  {
    namespace opening
    {
      class OpeningBookTracer;
    } // namespace opening
  } // namespace record
  namespace game_playing
  {
    class GameState;
    class ComputerPlayer
    {
    public:
      virtual ~ComputerPlayer();
      virtual void pushMove(Move m)=0;
      virtual void popMove()=0;
      virtual const Move selectBestMove(const GameState&)=0;
    };

    class RandomPlayer
    {
    public:
      ~RandomPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&);
    };

    class MtdfPlayer : public ComputerPlayer
    {
      int limit;
      int node_limit;
      int table_size;
    public:
      MtdfPlayer();
      ~MtdfPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&);
    };

    class ComputerPlayerWithBook : public ComputerPlayer
    {
      boost::scoped_ptr<record::opening::OpeningBookTracer> book;
      boost::scoped_ptr<ComputerPlayer> searcher;
    public:
      /** 所有権移転: new したものを渡すこと */
      ComputerPlayerWithBook(record::opening::OpeningBookTracer*,
			     ComputerPlayer*);
      ~ComputerPlayerWithBook();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&);
    };

    
  } // namespace game_playing
} // namespace osl

#endif /* _COMPUTERPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
