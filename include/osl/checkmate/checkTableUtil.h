/* checkTableUtil.h
 */
#ifndef _CHECKTABLEUTIL_H
#define _CHECKTABLEUTIL_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/hash/hashKey.h"
#include <cassert>
namespace osl
{
  namespace hash
  {
    class HashKey;
  }
  namespace checkmate
  {
    struct CheckTableUtil
    {
      template <class Table>
      static
      void allocate(CheckHashRecord*& record, Table& table, 
		    const HashKey& key, PieceStand white_stand,
		    const PathEncoding& path,
		    CheckHashRecord *parent)
      {
	check_assert(record == 0);
	record = table.allocate(key, white_stand, path);
	if (! record->parent)
	{
	  record->parent = parent;
	  record->distance = parent->distance+1;
	}
      }

      static PieceStand nextStand(Player pl, PieceStand prev, Move move)
      {
	assert(move.isValid());
	PieceStand result = prev;
	if (move.player() == pl)
	{
	  if (const Ptype ptype = move.capturePtype())
	  {
	    result.add(unpromote(ptype));
	  }
	  else if (move.isDrop())
	  {
	    const Ptype ptype = move.ptype();
	    check_assert(prev.get(ptype));
	    result.sub(ptype);
	  }
	}
	return result;
      }

      /**
       * white_stand を作ってからrecordを確保する
       */
      template <class Table>
      static
      void allocate(Move last_move, CheckHashRecord*& record, Table& table, 
		    const HashKey& key, const PathEncoding& path,
		    CheckHashRecord *parent)
      {
	assert(parent);
	const PieceStand white_stand = nextStand(WHITE, parent->stand(WHITE),
						 last_move);
	allocate(record, table, key, white_stand, path, parent);
      }

      /**
       * keyBefore と pathBefore に nextMove を指した後のものにしてから
       * record を確保する
       */
      template <class Table>
      static
      void allocateNext(Move next_move, 
			CheckHashRecord*& record, Table& table, 
			const HashKey& key_before, 
			const PathEncoding& path_before,
			CheckHashRecord *parent)
      {
	assert(parent);
	const PieceStand white_stand = nextStand(WHITE, parent->stand(WHITE),
						 next_move);
	return allocate(record, table, key_before.newHashWithMove(next_move), 
			white_stand,
			PathEncoding(path_before, next_move), parent);
      }
    };

  } // namespace checkmate
} // namespace osl

#endif /* _CHECKTABLEUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
