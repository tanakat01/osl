/* moveLogProbSet.h
 */
#ifndef _MOVELOGPROBSET_H
#define _MOVELOGPROBSET_H

#include "osl/moveMap.h"
#include "osl/moveLogProb.h"

namespace osl
{

  struct MoveLogProbSet : public MoveMap<MoveLogProb>
  {
    /** 
     * 未登録だったり，実現確率がより高かったら登録する
     * @return 登録したかどうか
     */
    bool assignIfBetter(const MoveLogProb& move, int margin=0)
    {
      MoveLogProb *recordedMove = find(move.getMove());
      if (recordedMove)
      {
	// 既により高い確率の手が入っていたら登録しない
	// 低い確率の手は上書きする
	if (recordedMove->getLogProb() <= move.getLogProb() + margin)
	  return false;
	*recordedMove = move;
      }
      else
      {
	insertNoCheck(move);
      }
      return true;
    }
  };

} // namespace osl


#endif /* _MOVELOGPROBSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
