/* libertyEstimator.h
 */
#ifndef _LIBERTYESTIMATOR_H
#define _LIBERTYESTIMATOR_H

#include "osl/piece.h"
#include "osl/move.h"
namespace osl
{
  namespace checkmate
  {
    struct PureLibertyEstimator
    {
      /** @return move 後の玉のまわりの利きのないマス(の予想) */
      template <class State>
      static void attackH(Player attacker, const State& state, Move move, 
			  unsigned int& proofNumber, 
			  unsigned int& disProofNumber)
      {
	const Player defender = alt(attacker);
	const Position kingPosition = state.getKingPosition(defender);
	proofNumber = std::max(safePositionsAfterAttack(state, attacker, move, kingPosition),
			       1);
	disProofNumber = 1;
      }
      /** @return move 後の玉のまわりの利きのあるマス(の予想) */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
			   unsigned int& proofNumber, 
			   unsigned int& disProofNumber)
      {
	proofNumber = 1;
	disProofNumber = 1;
      }

      template <class State>
      static int safePositionsAfterAttack(const State& state, Player,
					  Move attack, Position kingPosition);
      template <class State>
      static int safePositionsAfterMove(const State& state, Player,
					Move attack, Position kingPosition,
					Piece attackPiece);
      template <class State>
      static int safePositionsAfterDrop(const State& state, Player,
					Move attack, Position kingPosition);
    private:
      template <class State>
      static void countIfSafePosition(int& count, Player attacker, 
				      const State& state, 
				      Position target, Move attack, 
				      Piece attackPiece)
      {
	if (isEmpty(state.getPieceAt(target))
	    && (! state.hasEffectNotBy(attacker, attackPiece, target))
	    && (! state.hasEffectFromTo(getPtypeO(attack), getTo(attack), target)))
	  ++count;
      }
      template <class State>
      static void countIfSafePosition(int& count, Player attacker, 
				      const State& state, 
				      Position target, Move attack)
      {
	if (isEmpty(state.getPieceAt(target))
	    && (! state.hasEffectBy(attacker, target))
	    && (! state.hasEffectFromTo(getPtypeO(attack), getTo(attack), target)))
	  ++count;
      }
    };
    /**
     * 玉の動ける場所を基本としたHの推定.
     * 駒を取る/捨てるなども多少考慮する.
     */
    struct LibertyEstimator
    {

      /** 攻撃側の move に対する proofNumber と disProofNumber を予想する */
      template <class State>
      static void attackH(Player attacker, const State&, Move move, 
			  unsigned int& proofNumber, unsigned int& disProofNumber);
      /** 防御側の move に対する proofNumber と disProofNumber を予想する */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
			   unsigned int& proofNumber, unsigned int& disProofNumber);
    };

  } // namespace checkmate
} // namespace osl

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterAttack(const State& state, Player attacker,
			 Move attack, Position kingPosition)
{
  assert(attacker == getPlayer(attack));
  const Position from = getFrom(attack);
  if (isOffBoard(from))
    return safePositionsAfterDrop(state, attacker, attack, kingPosition);
  const Piece attackPiece = state.getPieceOnBoard(from);
  return safePositionsAfterMove(state, attacker, attack, kingPosition,
				attackPiece);
}

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterMove(const State& state, Player attacker,
		       Move attack, Position kingPosition, Piece attackPiece)
{
  // 効率化は後回し
  int result = 0;
  Position target = kingPosition + DirectionPlayerTraits<UL,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<U,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<UR,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<L,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<R,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<DL,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<D,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  target = kingPosition + DirectionPlayerTraits<DR,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack, attackPiece);
  return result;
}

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterDrop(const State& state, Player attacker,
		       Move attack, Position kingPosition)
{
  // 効率化は後回し
  int result = 0;
  Position target = kingPosition + DirectionPlayerTraits<UL,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<U,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<UR,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<L,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<R,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<DL,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<D,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<DR,BLACK>::offset;
  countIfSafePosition(result, attacker, state, target, attack);
  return result;
}

template<typename State>
void osl::checkmate::LibertyEstimator::
attackH(Player attacker, const State& state, Move move, 
		unsigned int& proofNumber, unsigned int& disProofNumber)
{
  const Player defender = alt(attacker);
  const Position kingPosition = state.getKingPosition(defender);
  proofNumber = std::max(PureLibertyEstimator::
			 safePositionsAfterAttack(state, attacker, move, kingPosition),
			 1);
  // 功罪はあるが，速くなる問題の方が多そう
  if (state.hasEffectNotBy(defender, state.getPieceOnBoard(kingPosition),
			   getTo(move)))
    ++proofNumber;

  const Position from=getFrom(move);
  const Position to=getTo(move);
  if ((isOffBoard(from) 
       && (state.countEffect2(attacker,to) >= state.countKingEffect(defender,to)))
      || (! isOffBoard(from) 
	  && state.countEffect2(attacker,to) > state.countKingEffect(defender,to)))
  {
    /** 取られない or 効きがある場合は先にやってみる */
    disProofNumber=2;
  }
  else if (getCapturePtype(move)!=PTYPE_EMPTY)
  {
    /** 駒を取る */
    Ptype capturePtype=unpromote(getCapturePtype(move));
    if ((capturePtype == SILVER)
	|| (capturePtype == GOLD))
    {
      disProofNumber=2;
    }
    else
    {
      proofNumber+=1;
      disProofNumber=1;
    }
  }
  else
  {
    proofNumber+=1;
    disProofNumber=1;
  }
}

template<typename State>
void osl::checkmate::LibertyEstimator::
defenseH(Player P, const State& state, Move move, 
		 unsigned int& proofNumber, unsigned int& disProofNumber)
{
  /** captureは価値が高い */
  if (getCapturePtype(move)!=PTYPE_EMPTY)
  {
    proofNumber=2;
    disProofNumber=1;
  }
  else if (getPtype(move)==KING)
  {
    proofNumber=1;
    disProofNumber=1;
  }
  else if (! isOffBoard(getFrom(move))
	   && state.hasEffectNotBy(alt(P),state.getPieceOnBoard(getFrom(move)),
				    getTo(move)))
  {
    proofNumber=2;
    disProofNumber=1;
  }
  else
  {
    proofNumber=1;
    disProofNumber = 2;
  }
}

#endif /* _LIBERTYESTIMATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
