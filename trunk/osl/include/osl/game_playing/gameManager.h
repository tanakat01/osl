/* gameManager.h
 */
#ifndef GAMEPLAYING_GAMEMANAGER_H
#define GAMEPLAYING_GAMEMANAGER_H
#include "osl/move.h"
#include "osl/csa_time.h"
#include "osl/carray.h"
// Sennichite only
#include "osl/repetitionCounter.h" 

namespace osl
{
  namespace game_playing
  {
    class GameState;
    class CsaLogger;
    class ComputerPlayer;
    
    class GameManager
    {
    protected:
      CArray<ComputerPlayer*,2> players;
      CArray<bool,2> computers;
      boost::scoped_ptr<GameState> state;
      CsaLogger& logger;
      CsaTime csa_time;
      
      ComputerPlayer *player(Player turn) const
      {
	return players[playerToIndex(turn)];
      }
    public:
      struct EndGame {};
      /**
       * @param black, white 0 の場合，その手番をコンピュータにできない
       */
      GameManager(ComputerPlayer *black, ComputerPlayer *white, CsaLogger& l);
      virtual ~GameManager();
      void load(const char *csa_filename, bool verbose=false);

      void setComputerPlayer(Player turn, bool is_computer)
      {
	computers[playerToIndex(turn)] = is_computer;
      }
      bool isComputer(Player turn) const 
      {
	return computers[playerToIndex(turn)] && player(turn); 
      }

      const Move computerMove(int& seconds);
      int eval(Player turn, Move m);
    protected:
      Sennichite pushMove(Move, int seconds);
      void popMove();
    };

  } // namespace game_playing
} // namespace osl

#endif /* _GAMEMANAGER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
