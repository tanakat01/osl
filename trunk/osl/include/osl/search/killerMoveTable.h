/* killerMoveTable.h
 */
#ifndef _KILLERMOVETABLE_H
#define _KILLERMOVETABLE_H

#include "osl/moveLogProb.h"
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
      static const int KillerMoveMax = 30;
    private:
      CArray<MoveLogProb,KillerMoveMax> killerMoves;
    public:
      KillerMoveTable();
      ~KillerMoveTable();
      void clear();
      void setMove(size_t i, const MoveLogProb& move, int prob)
      {
	assert(move.getMove().isValid());
	killerMoves[i] = move;
	killerMoves[i].setLogProbAtLeast(prob);
      }
      const MoveLogProb& operator[](size_t i) const
      {
	return killerMoves[i];
      }
    };
  } // namespace search
} // namespace osl

#endif /* _KILLERMOVETABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
