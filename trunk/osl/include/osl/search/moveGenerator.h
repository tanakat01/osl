/* moveGenerator.h
 */
#ifndef _MOVEGENERATOR_H
#define _MOVEGENERATOR_H

#include "osl/search/simpleHashRecord.h"
#include "osl/rating/ratingEnv.h"
#include "osl/progress/progress32.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/container/moveStack.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray2d.h"
#include <boost/cstdint.hpp>

namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      class CategoryMoveVector;
    }
  }
  namespace search
  {
    class SearchState2;
    class MoveMarker
    {
      typedef uint8_t value_t;
      CArray2d<value_t,Offset::BOARD_HEIGHT*9,Piece::SIZE*2+PTYPE_SIZE> marker;
      value_t cur;
    public:
      MoveMarker();
      void clear();
      static unsigned int pieceIndex(const NumEffectState& state, Move m)
      {
	if (m.isPass() || m.isDrop()) 
	  return Piece::SIZE*2+m.ptype();
	int base = state.getPieceOnBoard(m.from()).number();
	if (m.isPromote())
	  return base+ Piece::SIZE;
	return base;
      }
      static unsigned int toIndex(Move m)
      {
	return m.to().index()-Position::onBoardMin().index();
      }
      void registerMove(const NumEffectState& state, Move m)
      {
	marker(toIndex(m), pieceIndex(state,m)) = cur;
      }
      bool registerIfNew(const NumEffectState& state, Move m);
      bool registered(const NumEffectState& state, Move m) const;
    };
    class MoveGenerator
    {
      enum State { 
	INITIAL, KING_ESCAPE, TAKE_BACK, BREAK_THREATMATE, CAPTURE, TACTICAL_FINISH, 
	TESUJI, ALL, FINISH 
      };
      typedef void (MoveGenerator::*generator_t)(const SearchState2&);
      static const CArray2d<generator_t, 2, FINISH> Generators;
      static const CArray<const char *, FINISH> GeneratorNames;
      MoveLogProbVector moves;
      MoveLogProbVector bad_capture;
      int cur_state;
      size_t cur_index;
      SimpleHashRecord *record;
      int limit;
      int tried;
      int max_see;
      MoveMarker marker;
      RatingEnv env;
      Progress32 progress;
      bool in_quiesce;
    public:
      MoveGenerator();
      void init(int limit, SimpleHashRecord *record, Progress32,
		const NumEffectState&, Move hash_move, bool quiesce=false);
      /** @param P turn */
      template <Player P>
      const MoveLogProb nextTacticalMove(const SearchState2& state) 
      {
	assert(cur_state < TACTICAL_FINISH);
	if (cur_index < moves.size()) {
	  ++tried;
	  return moves[cur_index++];
	}
	return nextTacticalMoveWithGeneration<P>(state);
      }
      template <Player P>
      const MoveLogProb nextMove(const SearchState2& state) 
      {
	assert(cur_state >= TACTICAL_FINISH);
	if (cur_index < moves.size()) {
	  ++tried;
	  return moves[cur_index++];
	}
	if (cur_state < FINISH)
	  return nextMoveWithGeneration<P>(state);
	return MoveLogProb();
      }

      /** killer move など */
      void registerMove(const NumEffectState& state, Move m)
      {
	++tried;
	if (! m.isNormal())
	  return;
	marker.registerMove(state, m);
      }
      
      int triedMoves() const { return tried; }
      const PieceMask& myPins() const { return env.my_pin; }
      void dump() const;

      // construct直後に呼ぶこと
      void generateAll(Player P, const SearchState2& state, 
		       category::analyzer::CategoryMoveVector&);
      template <Player P>
      void generateAll(const SearchState2&, MoveLogProbVector&);
      void generateAll(Player P, const SearchState2& state, MoveLogProbVector& out);

      template <Player P>
      static Piece findAttacked1(const NumEffectState& state, 
				 const PieceMask&, const PieceMask&);

      const MoveLogProbVector& generated() const { return moves; }
      static int captureValue(Ptype);
      static bool king8(const NumEffectState&, Move, Position, Position);
      static int distancePenalty(const NumEffectState&, Move, Position, Position);
      static int see(const NumEffectState&, Move);
      template <Player P>
      static void quiesceCapture(const NumEffectState&, Position, MoveVector&);
    private:
      template <Player P>
      const MoveLogProb nextMoveWithGeneration(const SearchState2&) ;
      template <Player P>
      const MoveLogProb nextTacticalMoveWithGeneration(const SearchState2&) ;
      template <Player P>
      void generateKingEscape(const SearchState2& state);
      template <Player P>
      void generateTakeBack(const SearchState2& state);
      template <Player P>
      void generateBreakThreatmate(const SearchState2& state);
      template <Player P>
      void generateCapture(const SearchState2& state);
      template <Player P>
      void generateTesuji(const SearchState2& state);
      template <Player P>
      void generateAllExp(const SearchState2& state);
      template <Player P>
      void generateAll(const SearchState2& state);
    };
  }
}


#endif /* _MOVEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
