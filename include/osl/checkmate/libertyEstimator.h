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
			  unsigned int& disproofNumber)
      {
	const Player defender = alt(attacker);
	const Position kingPosition = state.getKingPosition(defender);
	proofNumber = std::max(safePositionsAfterAttack(state, attacker, move, kingPosition),
			       1);
	disproofNumber = 1;
      }
      /** @return move 後の玉のまわりの利きのあるマス(の予想) */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
			   unsigned int& proofNumber, 
			   unsigned int& disproofNumber)
      {
	proofNumber = 1;
	disproofNumber = 1;
      }

      template <class State>
      static int safePositionsAfterAttack(const State& state, Player,
					  Move attack, Position kingPosition);
      template <class State>
      static int safePositionsAfterMove(const State& state, Player,
					Move attack, Position kingPosition,
					Piece attack_piece);
      template <class State>
      static int safePositionsAfterDrop(const State& state, Player,
					Move attack, Position kingPosition);
    private:
      /**
       * attack_piece が動いた場合
       */
      template <class State>
      static void countIfSafePosition(int& count, Player attacker, 
				      const State& state, 
				      Position target, Move attack, 
				      Piece attack_piece)
      {
	if (state.getPieceAt(target).isEmpty()
	    && (! state.hasEffectNotBy(attacker, attack_piece, target))
	    && (! state.hasEffectFromTo(attack.ptypeO(), attack.to(), target)))
	  ++count;
      }
      /**
       * dropの場合
       */
      template <class State>
      static void countIfSafePosition(int& count, Player attacker, 
				      const State& state, 
				      Position target, Move attack)
      {
	if (state.getPieceAt(target).isEmpty()
	    && (! state.hasEffectBy(attacker, target))
	    && (! state.hasEffectFromTo(attack.ptypeO(), attack.to(), target)))
	  ++count;
      }
    };
    /**
     * 玉の動ける場所を基本としたHの推定.
     * 駒を取る/捨てるなども多少考慮する.
     */
    struct LibertyEstimator
    {

      /** 攻撃側の move に対する proofNumber と disproofNumber を予想する */
      template <class State>
      static void attackH(Player attacker, const State&, Move move, 
			  unsigned int& proofNumber, unsigned int& disproofNumber);
      /** 防御側の move に対する proofNumber と disproofNumber を予想する */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
			   unsigned int& proofNumber, unsigned int& disproofNumber);
    };

  } // namespace checkmate
} // namespace osl

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterAttack(const State& state, Player attacker,
			 Move attack, Position kingPosition)
{
  assert(attacker == attack.player());
  const Position from = attack.from();
  if (from.isPieceStand())
    return safePositionsAfterDrop(state, attacker, attack, kingPosition);
  const Piece attack_piece = state.getPieceOnBoard(from);
  return safePositionsAfterMove(state, attacker, attack, kingPosition,
				attack_piece);
}

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterMove(const State& state, Player attacker,
		       Move attack, Position kingPosition, Piece attack_piece)
{
  // 効率化は後回し
  int result = 0;
  Position target = kingPosition + DirectionPlayerTraits<UL,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<U,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<UR,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<L,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<R,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<DL,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<D,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  target = kingPosition + DirectionPlayerTraits<DR,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack, attack_piece);
  return result;
}

template<typename State> inline
int osl::checkmate::PureLibertyEstimator::
safePositionsAfterDrop(const State& state, Player attacker,
		       Move attack, Position kingPosition)
{
  // 効率化は後回し
  int result = 0;
  Position target = kingPosition + DirectionPlayerTraits<UL,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<U,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<UR,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<L,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<R,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<DL,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<D,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  target = kingPosition + DirectionPlayerTraits<DR,BLACK>::offset();
  countIfSafePosition(result, attacker, state, target, attack);
  return result;
}

template<typename State>
void osl::checkmate::LibertyEstimator::
attackH(Player attacker, const State& state, Move move, 
		unsigned int& proofNumber, unsigned int& disproofNumber)
{
  const Player defender = alt(attacker);
  const Position kingPosition = state.getKingPosition(defender);
  proofNumber = std::max(PureLibertyEstimator::
			 safePositionsAfterAttack(state, attacker, move, kingPosition),
			 1);
  // 功罪はあるが，速くなる問題の方が多そう
  if (state.hasEffectNotBy(defender, state.getPieceOnBoard(kingPosition),
			   move.to()))
    ++proofNumber;

  const Position from=move.from();
  const Position to=move.to();
  if ((from.isPieceStand() 
       && (state.countEffect2(attacker,to) >= state.countKingEffect(defender,to)))
      || (! from.isPieceStand() 
	  && state.countEffect2(attacker,to) > state.countKingEffect(defender,to)))
  {
    /** 取られない or 効きがある場合は先にやってみる */
    disproofNumber=2;
  }
  else if (move.capturePtype()!=PTYPE_EMPTY)
  {
    /** 駒を取る */
    Ptype capturePtype=unpromote(move.capturePtype());
    if ((capturePtype == SILVER)
	|| (capturePtype == GOLD))
    {
      disproofNumber=2;
    }
    else
    {
      proofNumber+=1;
      disproofNumber=1;
    }
  }
  else
  {
    proofNumber+=1;
    disproofNumber=1;
  }
}

template<typename State>
void osl::checkmate::LibertyEstimator::
defenseH(Player P, const State& state, Move move, 
		 unsigned int& proofNumber, unsigned int& disproofNumber)
{
  /** captureは価値が高い */
  if (move.capturePtype()!=PTYPE_EMPTY)
  {
    proofNumber=2;
    disproofNumber=1;
  }
  else if (move.ptype()==KING)
  {
    proofNumber=1;
    disproofNumber=1;
  }
  else if (! move.isDrop()
	   && state.hasEffectNotBy(alt(P),state.getPieceOnBoard(move.from()),
				    move.to()))
  {
    proofNumber=2;
    disproofNumber=1;
  }
  else
  {
    proofNumber=1;
    disproofNumber = 2;
  }
}

#endif /* _LIBERTYESTIMATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
