#ifndef _ADD_EFFECT8_TABLE_H
#define _ADD_EFFECT8_TABLE_H

#include "osl/ptype.h"
#include "osl/offset32.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray2d.h"

#include <algorithm> // for std::pair
#include <iostream> // only for debug

namespace osl
{
  namespace move_generator
  {
    /**
     * 利きをつける手を生成するためのテーブル．
     * 
     */
    typedef std::pair<Offset,Offset> OffsetPair;
    typedef std::pair<Position,Offset> PO;
    typedef std::pair<Position,OffsetPair> POO;
    class AddEffect8Table
    {
      static const int maxDropPosition=32;
      CArray2d<Position,Position::SIZE,maxDropPosition> dropPosition[PTYPE_SIZE];
      static const int maxLongDropDirect=8;
      CArray2d<Offset,Position::SIZE,maxLongDropDirect> longDropDirect[PTYPE_SIZE];

      static const int maxLongDropPosition=32;
      CArray2d<PO,Position::SIZE,maxLongDropPosition> longDropPosition[PTYPE_SIZE];
      static const int maxLongDrop2Position=8;
      CArray2d<POO,Position::SIZE,maxLongDrop2Position> longDrop2Position[PTYPE_SIZE];

      static const int maxShortMoveOffset=32;
      CArray2d<Offset,Offset32::SIZE,maxShortMoveOffset> shortMoveOffset[PTYPE_SIZE];
      static const int maxShortPromoteMoveOffset=32;
      CArray2d<Offset,Offset32::SIZE,maxShortPromoteMoveOffset> shortPromoteMoveOffset[PTYPE_SIZE];
      static const int maxLongMoveOffset=32;
      CArray2d<OffsetPair,Offset32::SIZE,maxLongMoveOffset> longMoveOffset[PTYPE_SIZE];
      CArray<OffsetPair,Offset32::SIZE> betweenOffset[PTYPE_SIZE];
    public:
      AddEffect8Table();

      /**
       * ptypeの駒を打って敵の玉の8近傍に短い利きがつく地点の相対位置.
       * 長い利きを8近傍内につけるのも可
       * 黒から見てkingPosition+offsetに駒を打つと良い
       * 手番から見た相手の玉のPosition
       */
      Position getDropPosition(Ptype ptype,Position kingPosition,int i) const
      {
	//	std::cerr << "getDropOffset(" << ptype << "," << i << ")" << std::endl;
	return dropPosition[ptype](kingPosition.index(),i);
      }

      /**
       * ptypeの駒を打って敵の玉の8近傍に長い利きをつける.
       * 間に駒がなければ，王手になるタイプ
       */
      Offset getLongDropDirect(Ptype ptype,Position kingPosition,int i) const
      {
	return longDropDirect[ptype](kingPosition.index(),i);
      }

      /**
       * ptypeの駒を打って敵の玉の8近傍に長い利きをつける.
       * 1方向
       * 黒から見てkingPosition+firstに打つ手から始めて，+secondしていっても
       * emptyならOK
       */
      PO getLongDropPosition(Ptype ptype,Position kingPosition,int i) const
      {
	return longDropPosition[ptype](kingPosition.index(),i);
      }

      /**
       * ptypeの駒を打って敵の玉の8近傍に長い利きをつける.
       * 1方向
       * 黒から見てkingPosition+firstに打つ手から始めて，+secondしていっても
       * emptyならOK
       */
      POO getLongDrop2Position(Ptype ptype,Position kingPosition,int i) const
      {
	return longDrop2Position[ptype](kingPosition.index(),i);
      }

      /**
       * ptypeの駒を動かして(長い動きも可
       * )敵の玉の8近傍に短い利きがつく地点の相対位置.
       * 黒から見てkingPosition+offsetに駒を移動すると良い
       * @param isPromote - promoteするかしないか
       * @param ptype - 移動前の駒の種類
       * @param o32 - targetからみたfromの相対位置 = Offset32(from,target)
       * @param i - 何番目か
       */
      Offset getShortMoveOffset(bool isPromote,Ptype ptype,Offset32 o32,int i) const
      {
	if(!isPromote){
	  assert(i<maxShortMoveOffset);
	  return shortMoveOffset[ptype](o32.index(),i);
	}
	else{
	  assert(i<maxShortPromoteMoveOffset);
	  return shortPromoteMoveOffset[ptype](o32.index(),i);
	}
      }
      /**
       * ptypeの駒を動かして敵の玉の8近傍に長い利きがつく地点の相対位置.
       * 黒から見てkingPosition+firstに駒を移動できて，
       * kingPosition+secondとの間がずっとemptyなら良い
       * @param ptype - 移動前の駒の種類
       * @param o32 - targetからみたfromの相対位置 = Offset32(from,target)
       * @param i - 何番目か
       */
      OffsetPair getLongMoveOffset(Ptype ptype,Offset32 o32,int i) const
      {
	assert(i<maxLongMoveOffset);
	return longMoveOffset[ptype](o32.index(),i);
      }
      /**
       * ptypeの駒が敵の駒がなければ8近傍に長い利きがある場合.
       * 黒からsecondの方向にたどってkingPosition+firstまでに邪魔が1つなら良い
       * @param ptype - 移動前の駒の種類
       * @param o32 - targetからみたfromの相対位置 = Offset32(from,target)
       */
      OffsetPair getBetweenOffset(Ptype ptype,Offset32 o32) const
      {
	return betweenOffset[ptype][o32.index()];
      }
    private:
      void initDropPosition();
      void initLongDropPosition();
      void initMoveOffset();
    };
    extern const AddEffect8Table Add_Effect8_Table;

  } // namespace move_generator
} // namespace osl
#endif /* _ADD_EFFECT8_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
