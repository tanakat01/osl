/* gameManager.h
 */
#ifndef _GAMEMANAGER_H
#define _GAMEMANAGER_H
#include "osl/move.h"
#include "osl/csa_time.h"
#include "osl/carray.h"
// Sennichite only
#include "osl/repetitionCounter.h" 

namespace osl
{
  class CsaTime;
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
      GameState& state;
      CsaLogger& logger;
      CsaTime csa_time;
    public:
      struct EndGame {};
      /**
       * @param black, white 0 の場合，その手番をコンピュータにできない
       */
      GameManager(ComputerPlayer *black, ComputerPlayer *white,
		  GameState& s, CsaLogger& l);
      virtual ~GameManager();
      void setComputerPlayer(Player turn, bool is_computer)
      {
	computers[playerToIndex(turn)] = is_computer;
      }
      bool isComputer(Player turn) const 
      {
	return computers[playerToIndex(turn)] && players[playerToIndex(turn)]; 
      }
      const Move computerMove(int& seconds);
      int eval(Player turn, Move m);
    protected:
      Sennichite pushMove(Move, int seconds);
    };

    class CuiClient : public GameManager
    {
    protected:
      std::istream& is;
    public:
      CuiClient(ComputerPlayer *black, ComputerPlayer *white,
		GameState& s, CsaLogger& l,
		std::istream&);
      ~CuiClient();
      void run();
    protected:
      virtual void readAndProcessCommand()=0;
      virtual void processComputerMove(Move, int seconds)=0;
    };

    class GnuShogiClient : public CuiClient
    {
    public:
      GnuShogiClient(ComputerPlayer *black, ComputerPlayer *white,
		     GameState& s, CsaLogger& l,
		     std::istream&);
      ~GnuShogiClient();
    private:
      void readAndProcessCommand();
      void processComputerMove(Move, int seconds);
    };

    class CsaClient : public CuiClient
    {
    public:
      CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		GameState& s, CsaLogger& l,
		std::istream&);
      ~CsaClient();
    private:
      void readAndProcessCommand();
      void processComputerMove(Move, int seconds);
    };
  } // namespace game_playing
} // namespace osl

#endif /* _GAMEMANAGER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
