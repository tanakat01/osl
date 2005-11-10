/* breakThreatmate.cc
 */
#include "osl/category/breakThreatmate.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_action/store.h"
#include "osl/boardTable.h"

void osl::category::
BreakThreatmate::generateBreakDrop(const NumEffectState& state, Position to,
				   int default_prob,
				   MoveLogProbVector& out)
{
  const Player Turn = state.getTurn();
  default_prob = std::max(default_prob, 200);
  if (state.hasPieceOnStand(Turn, PAWN))
  {
    if (! state.isPawnMaskSet(Turn, to.x()))
      out.push_back(MoveLogProb(Move(to, PAWN, Turn), default_prob-100));
  }
  if (state.hasPieceOnStand(Turn, LANCE))
    out.push_back(MoveLogProb(Move(to, LANCE, Turn), default_prob-50));
  if (state.hasPieceOnStand(Turn, KNIGHT))
    out.push_back(MoveLogProb(Move(to, KNIGHT, Turn), default_prob));
  if (state.hasPieceOnStand(Turn, SILVER))
    out.push_back(MoveLogProb(Move(to, SILVER, Turn), default_prob));
  if (state.hasPieceOnStand(Turn, GOLD))
    out.push_back(MoveLogProb(Move(to, GOLD, Turn), default_prob));
  if (state.hasPieceOnStand(Turn, BISHOP))
    out.push_back(MoveLogProb(Move(to, BISHOP, Turn), default_prob));
  if (state.hasPieceOnStand(Turn, ROOK))
    out.push_back(MoveLogProb(Move(to, ROOK, Turn), default_prob));
}

// yoshiki's suggestion ¶ð¼è¤ê 50, ÉáÄÌ 100, ¶ð¼Î¤Æ 400 
void osl::category::BreakThreatmate::
generateBreak(const NumEffectState& state, Move threatmate_move,
	      MoveLogProbVector& out)
{
  assert(threatmate_move.isNormal());
  const Player Turn = state.getTurn();
  
  MoveVector all_moves;
  move_action::Store store(all_moves);
  assert(threatmate_move.isNormal());
  const Position target = threatmate_move.to();

  move_generator::GenerateAddEffect<false>::generate<NumEffectState>
    (Turn, state, target, store);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    const Ptype ptype = p->ptype();
    if (ptype == KING)
      continue;			// KING_WALK will generate
    if (! p->isDrop())
    {
      if (isMajor(ptype)
	  && state.hasEffectByPiece(state.getPieceOnBoard(p->from()), target))
	continue;			// already have effect
    }
    const Position to = p->to();
    const int me = state.countEffect(Turn, to) + (p->isDrop() ? 1 : 0);
    const int op = state.countEffect(alt(Turn), to);
    int prob = (p->isDrop() ? 200 : 250); // delay drop
    if (p->capturePtype() != PTYPE_EMPTY)
    {
      prob -= 100;
    }
    else
    { 
      if (isMajor(ptype)
	  || ((ptype == GOLD || ptype == SILVER)
	      && (to.x() == 1 || to.x() == 9)))
      {
	prob += 100;
      }
      if (! ((me >= 2) || (op == 0)))
      {
	prob += 100;
      }
    }
    out.push_back(MoveLogProb(*p, prob));
  }
  if (threatmate_move.isDrop())
  {
    const int drop_prob = (state.hasEffectBy(alt(Turn), target) ? 400 : 200);
    generateBreakDrop(state, target, drop_prob, out);
  }
  else
  {
    // not drop
    const Position from = threatmate_move.from();
    const Offset offset
      = Board_Table.getShortOffsetNotKnight(Offset32(target, from));
    if (! offset.zero())
    {
      for (Position to = from + offset; to != target; to += offset) 
      {
	assert(to.isOnBoard());
	assert(state.getPieceOnBoard(to) == Piece::EMPTY());
	const int drop_prob = (state.hasEffectBy(Turn, to) ? 200 : 500);
	generateBreakDrop(state, to, drop_prob, out);
	all_moves.clear();
	move_generator::GenerateCapture::generate
	  (Turn, state, to, store);
	const int move_prob = (state.hasMultipleEffectBy(Turn, to) ? 200 : 500);
	for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
	     ++p)
	{
	  out.push_back(MoveLogProb(*p, move_prob));
	}
      }
    }
  }
  
  // king walk
  const Piece my_king = state.getKingPiece(Turn);
  all_moves.clear();
  GeneratePieceOnBoard::generate(Turn, state, my_king, all_moves);
  for (MoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end(); ++p)
  {
    if (state.hasEffectBy(alt(Turn), p->to()))
      continue;
    out.push_back(MoveLogProb(*p, 200));
  }

  // open king road
  const Position center = my_king.position();
  generateOpenRoad(state, center + DirectionTraits<U>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<UL>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<UR>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<L>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<R>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<D>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<DL>::blackOffset(), out);
  generateOpenRoad(state, center + DirectionTraits<DR>::blackOffset(), out);
}

void osl::category::BreakThreatmate::
generateOpenRoad(const NumEffectState& state, 
		 Position from, MoveLogProbVector& out)
{
  const Piece target = state.getPieceAt(from);
  if (! target.isPiece())
    return;
  const Player Turn = state.getTurn();
  if (target.owner() != Turn)
    return;

  MoveVector moves;
  GeneratePieceOnBoard::generate(Turn, state, target, moves);

  const int default_prob = 350;
  const int sacrifice_prob = 450;
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    const bool sacrifice = state.hasEffectBy(alt(Turn), p->to());
    out.push_back(MoveLogProb(*p, 
			      (sacrifice ? sacrifice_prob : default_prob)));
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
