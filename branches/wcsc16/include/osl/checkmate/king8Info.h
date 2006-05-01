/* king8Info.h
 */
#ifndef OSL_CHECKMATE_KING8INFO_H
#define OSL_CHECKMATE_KING8INFO_H

#include "osl/state/numEffectState.h"
#include "osl/misc/bitOp.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    /**
     * 敵玉の8近傍の状態を表す.
     * Dirは相手の玉に対してDir方向で王手をかける位置
     * 0-7 : 敵玉以外の利きがなく，自分の利きがある空白
     *       (駒を打つ候補となりうる点)
     * 8-15 : 敵玉がDirに移動可能
     * 16-23 : 空白か味方の駒(利き次第では移動可能になる)
     * 24-31 : 敵玉以外の利きがなく，自分の利きが2つ以上ある空白，敵駒
     *       (駒を動かす候補となりうる点)
     */
    struct King8Info
    {
      unsigned int value;
      explicit King8Info(unsigned int v) : value(v)
      {
      }

      template<Player P>
      static const King8Info make(NumEffectState const& state,Position king,PieceMask pinned);
      template<Player P>
      static const King8Info make(NumEffectState const& state,Position king);
      template<Player P>
      static const King8Info makeAndSetPin(NumEffectState const& state,Position king,
					   PieceMask& out);
      /** alt(attack) のking について計算 */
      static const King8Info make(Player attack, NumEffectState const& state);
      /** alt(attack) のking について計算. 副作用でpinも求める */
      static const King8Info makeAndSetPin(Player attack, NumEffectState const& state,
					   PieceMask& pins);

      /** 0-7 bit 目を返す */
      unsigned int dropCandidate() const
      {
	return value&0xff;
      }
      /** 8-15 bit 目を 0-7bitにshiftして返す */
      unsigned int liberty() const
      {
	return (value>>8)&0xff;
      }
      unsigned int libertyCount() const
      {
	return misc::BitOp::countBit(liberty());
      }
      /** 0-15bit */
      unsigned int libertyDropMask() const
      {
	return value&0xffff;
      }
      /** 16-23 bit 目を 0-7bitにshiftして返す */
      unsigned int libertyCandidate() const
      {
	return (value>>16)&0xff;
      }
      /** 24-31 bit 目を 0-7bitにshiftして返す */
      unsigned int moveCandidate() const
      {
	return (value>>24)&0xff;
      }
    private:
      /**
       * alt(P)の玉にDirの方向で迫るcanMoveMaskを計算する.
       * @param P(template) - 攻撃側のplayer
       * @param Dir(template) - 敵玉に迫る方向(shortの8方向)
       * @param state - 初期状態
       * @param target - alt(P)の玉があるpotision
       */
      template<Player P,Direction Dir>
      static unsigned int hasEffectMask(NumEffectState const& state,Position target,PieceMask pinned);
    };

    std::ostream& operator<<(std::ostream&, King8Info);
  } // namespace checkmate
  using checkmate::King8Info;
} // namespace osl

#endif /* OSL_CHECKMATE_KING8INFO_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

