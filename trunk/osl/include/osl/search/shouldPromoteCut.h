/* shouldPromoteCut.h
 */
#ifndef _SEARCH_SHOULDPROMOTECUT_H
#define _SEARCH_SHOULDPROMOTECUT_H

#include "osl/ptype.h"
#include "osl/player.h"
#include "osl/move.h"
namespace osl
{
  namespace search
  {
    /**
     * 探索で前向き枝刈して良い条件を一時的に書いておく
     *
     * 効果を把握したら手生成の段階で cut するのが better 
     */
    struct ShouldPromoteCut
    {
      /**
       * TODO: あと，2段目への香は必ず成るチェックをいれる
       */
      template <Player P>
      static bool canIgnore(Ptype ptype, Position to)
      {
	return to.canPromote<P>() 
	  && isBasic(ptype)
	  && Ptype_Table.isBetterToPromote(ptype);
      }
      template <Player P>
      static bool canIgnore(Ptype ptype, Position from, Position to)
      {
	return isBasic(ptype)
	  && Ptype_Table.isBetterToPromote(ptype)
	  && (to.canPromote<P>() 
	      || ((! from.isPieceStand()) && from.canPromote<P>()));
      }
      static bool canIgnore(Player P, Ptype ptype, Position to)
      {
	if (P == BLACK)
	  return canIgnore<BLACK>(ptype, to);
	else
	  return canIgnore<WHITE>(ptype, to);
      }
      /**
       * drop は通すチェック有り
       */
      static bool canIgnore(Move move)
      {
	return (! move.isDrop())
	  && canIgnore(move.player(), move.ptype(), move.to());
      }
    };
    

  } // namespace search
} // osl

#endif /* _SHOULDPROMOTECUT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
