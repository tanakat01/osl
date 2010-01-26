/* alphaBetaPlayer.h
 */
#ifndef GAMEPLAYING_ALPHABETAPLAYER_H
#define GAMEPLAYING_ALPHABETAPLAYER_H

#include "osl/game_playing/searchPlayer.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  namespace search
  {
    struct AlphaBeta2SharedRoot;
  }
  namespace game_playing
  {
    class AlphaBeta2ProgressEvalPlayer : public SearchPlayer
    {
    public:
      AlphaBeta2ProgressEvalPlayer();
      ~AlphaBeta2ProgressEvalPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, const search::TimeAssigned&);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };

    class AlphaBeta2OpenMidEndingEvalPlayer : public SearchPlayer
    {
      int multi_pv_width;
    public:
      AlphaBeta2OpenMidEndingEvalPlayer();
      ~AlphaBeta2OpenMidEndingEvalPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, const search::TimeAssigned&);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);

      const MoveWithComment analyzeWithSeconds(const GameState& gs, const search::TimeAssigned& org,
					       search::AlphaBeta2SharedRoot& out, int multi_pv_width);
      void enableMultiPV(int width) { multi_pv_width = width; }
    };

    class AlphaBeta3OpenMidEndingEvalPlayer : public SearchPlayer
    {
    public:
      AlphaBeta3OpenMidEndingEvalPlayer();
      ~AlphaBeta3OpenMidEndingEvalPlayer();
      ComputerPlayer* clone() const;

      const MoveWithComment searchWithSecondsForThisMove(const GameState&, const search::TimeAssigned&);
      bool isReasonableMove(const GameState&, Move move, int pawn_sacrifice);
    };
  } // namespace game_playing
} // namespace osl

#endif /* GAMEPLAYING_ALPHABETAPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
