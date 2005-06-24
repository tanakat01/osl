/* killerMoveTable.h
 */
#ifndef _KILLERMOVETABLE_H
#define _KILLERMOVETABLE_H

#include "osl/move.h"
#include "osl/misc/carray.h"
#include <cstddef>
#include <cassert>
namespace osl
{
  namespace search
  {
    /**
     * 単純なkiller move
     *
     * 深さごとの最善手を登録する．テーブルに登録されていない局面で，
     * 「自分が何を指そうが相手からこう指されると困る」と言うときに有
     * 効．最善の判定はいい加減で，その深さで最後にbestMoveとして発見されたmove
     *
     * 次善手(更新前のkiller move)も保持してみる?
     */
    class KillerMoveTable
    {
    public:
      static const int KillerMoveMax = 64;
    private:
      CArray<Move,KillerMoveMax> killer_moves;
    public:
      KillerMoveTable();
      ~KillerMoveTable();
      void clear();
      void setMove(size_t depth, const Move& move)
      {
	assert(move.isValid());
	killer_moves[depth] = move;
      }
      const Move operator[](size_t depth) const
      {
	return killer_moves[depth];
      }
    };
  } // namespace search
} // namespace osl

#endif /* _KILLERMOVETABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
