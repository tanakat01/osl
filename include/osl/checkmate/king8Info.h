/* king8Info.h
 */
#ifndef OSL_CHECKMATE_KING8INFO_H
#define OSL_CHECKMATE_KING8INFO_H

#include "osl/misc/bitOp.h"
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
      /** 24-31 bit 目を 0-7bitにshiftして返す */
      unsigned int moveCandidate() const
      {
	return (value>>24)&0xff;
      }
    };
  } // namespace checkmate
} // namespace osl

#endif /* OSL_CHECKMATE_KING8INFO_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

