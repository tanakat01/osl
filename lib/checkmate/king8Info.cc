/* king8Info.cc
 */
#include "osl/checkmate/king8Info.h"
#include "osl/effect_util/additionalEffect.h"
#include <bitset>
#include <iostream>

std::ostream& osl::checkmate::operator<<(std::ostream& os, King8Info info)
{
  typedef std::bitset<8> bs_t;
  os << bs_t(info.moveCandidate()) << " " 
     << bs_t(info.libertyCandidate()) << " " 
     << bs_t(info.liberty()) << " " 
     << bs_t(info.dropCandidate());
  return os;
}

template<osl::Player P,osl::Direction Dir>
unsigned int osl::checkmate::
King8Info::hasEffectMask(NumEffectState const& state,Position target)
{
  const Player altP=PlayerTraits<P>::opponent;
  Position pos=target-DirectionPlayerTraits<Dir,P>::offset();
  Piece p=state.getPieceAt(pos);
  if(p.canMoveOn<altP>()){ // 自分の駒か空白
    if(!state.hasEffectBy(P,pos)) // 自分の利きがない
      return 0x10100u<<static_cast<int>(Dir);
    else if(p.isEmpty() &&
	    state.countEffect(altP,pos)<2){ // 相手の利きが少ない
      // 香車の前の金のように，追加利きを入れないと弱い
      if(state.countEffect(P,pos)>=2 ||
	 effect_util::AdditionalEffect::hasEffect(state,pos,P))
	return 0x1010001u<<static_cast<int>(Dir);
      else
	return 0x10001u<<static_cast<int>(Dir);
    }
    else{
      return 0x10000u<<static_cast<int>(Dir);
    }
  }
  else if(!p.isEdge()){
    if(state.countEffect(altP,pos)>=2) return 0;
    if(state.countEffect(P,pos)>=2 ||
       effect_util::AdditionalEffect::hasEffect(state,pos,P))
      return 0x1000000u<<static_cast<int>(Dir);
    else
      return 0;
  }
  return 0u;
}

template<osl::Player P>
const osl::checkmate::King8Info osl::checkmate::
King8Info::make(NumEffectState const& state,Position target)
{
  unsigned int canMoveMask=hasEffectMask<P,UR>(state,target);
  canMoveMask|=hasEffectMask<P,R>(state,target);
  canMoveMask|=hasEffectMask<P,DR>(state,target);
  canMoveMask|=hasEffectMask<P,U>(state,target);
  canMoveMask|=hasEffectMask<P,D>(state,target);
  canMoveMask|=hasEffectMask<P,UL>(state,target);
  canMoveMask|=hasEffectMask<P,L>(state,target);
  canMoveMask|=hasEffectMask<P,DL>(state,target);
  return King8Info(canMoveMask);
}

const osl::checkmate::King8Info osl::checkmate::
King8Info::make(Player attack, NumEffectState const& state)
{
  const Position king=state.getKingPosition(alt(attack));
  if (attack == BLACK)
    return make<BLACK>(state, king);
  else
    return make<WHITE>(state, king);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

