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
	return canPromotePosition<P>(to) 
	  && isBasic(ptype)
	  && ptypeTable.isBetterToPromote(ptype);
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
	return (! isOffBoard(getFrom(move)))
	  && canIgnore(getPlayer(move), getPtype(move), getTo(move));
      }
    };
    

  } // namespace search
} // osl

#endif /* _SHOULDPROMOTECUT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
