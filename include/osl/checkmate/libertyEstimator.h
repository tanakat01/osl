/* libertyEstimator.h
 */
#ifndef _LIBERTYESTIMATOR_H
#define _LIBERTYESTIMATOR_H

namespace osl
{
  namespace checkmate
  {
    /**
     * 玉の動ける場所を基本としたHの推定.
     * 駒を取る/捨てるなども多少考慮する.
     */
    struct LibertyEstimator
    {
      /** @return move 後の玉のまわりの利きのないマス(の予想) */
      template <class State>
      static int safePositionsAfterAttack(const State&, Move attack);
      /** @return move 後の玉のまわりの利きのあるマス(の予想) */
      template <class State>
      static int dangerousPositionsAfterDefense(const State&, Move defense);

      /** 攻撃側の move に対する proofNumber と disProofNumber を予想する */
      template <class State>
      static void attackH(Player attacker, const State&, Move move, 
				  unsigned int& proofNumber, unsigned int& disProofNumber);
      /** 防御側の move に対する proofNumber と disProofNumber を予想する */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
				   unsigned int& proofNumber, unsigned int& disProofNumber);
    private:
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

  } // namespace checkmate
} // namespace osl

template<typename State> inline
int osl::checkmate::LibertyEstimator::
safePositionsAfterAttack(const State& state, Move attack)
{
  const Player attacker = getPlayer(attack);
  const Player defender = alt(attacker);
  const Position kingPosition = state.getKingPosition(defender);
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
#if 1
  // 功罪はあるが，速くなる問題の方が多そう
  if (state.hasEffectNotBy(defender, state.getPieceOnBoard(kingPosition),
			    getTo(attack)))
    ++result;
#endif
  return result;
}

template<typename State>
void osl::checkmate::LibertyEstimator::
attackH(Player attacker, const State& state, Move move, 
		unsigned int& proofNumber, unsigned int& disProofNumber)
{
  proofNumber = std::max(safePositionsAfterAttack(state, move),1);

  /** 取られない or 効きがある場合は先にやってみる */
  Position from=getFrom(move);
  Position to=getTo(move);
  if (!state.hasEffectBy(alt(attacker),to)
      || (isOffBoard(from) && state.hasEffectBy(attacker,to))
      || (!isOffBoard(from) 
	  && state.hasEffectNotBy(attacker,state.getPieceOnBoard(from),to)))
  {
    disProofNumber=2;
  }
  /** 駒を取る */
  else if (getCapturePtype(move)!=PTYPE_EMPTY)
  {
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
#if 0
  // 利きのあるマスの個数は王手を防ぐ必要があるだろうという近似
  // 成績は悪い
  disProofNumber = std::max(1, dangerousPositionsAfterDefense(move));
#endif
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
