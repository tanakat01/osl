/* searchMoveSet.h
 */
#ifndef _SEARCHMOVESET_H
#define _SEARCHMOVESET_H

#include "osl/container/linearMoveMap.h"
#include "osl/searchMove.h"

namespace osl
{
  namespace container
  {
    struct SearchMoveSet : public LinearMoveMap<SearchMove>
    {
      /** 
       * 未登録だったり，実現確率がより高かったら登録する
       * @return 登録したかどうか
       */
      bool assignIfBetter(const MoveLogProb& move, int margin=0)
      {
	Search *recorded_move = find(move.getMove());
	if (recorded_move)
	{
	  // 既により高い確率の手が入っていたら登録しない
	  // 低い確率の手は上書きする
	  if (recorded_move->moveLogProb().logProb() 
	      <= (move.moveLogProb().logProb() + margin))
	    return false;
	  *recorded_move = SearchMove(move);
	}
	else
	{
	  insertNoCheck(move);
	}
	return true;
      }
    };

  } // namespace container
  using container::SearchSet;
} // namespace osl


#endif /* _SEARCHMOVESET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
