/* effect5x3.h
 */
#ifndef PROGRESS_EFFECT5X3_H
#define PROGRESS_EFFECT5X3_H

#include "osl/state/numEffectState.h"
#include "osl/centering5x3.h"
#include <algorithm>
namespace osl
{
  namespace progress
  {
    /**
     * 玉の周囲5x3の領域に，利きがどの程度あるかを調べる.
     * 
     * TODO:
     * - 仕様の確定
     * -- 複数の利きが同じマスにある場合重ねて数えるかどうか
     * -- 持駒の数の扱い
     * - 差分計算
     * - プレイヤ毎の進行度
     */
    struct Effect5x3
    {
      static int makeProgress(Player defense, const NumEffectState&);
      static int makeProgress(const NumEffectState& state)
      {
	return makeProgress(BLACK, state) + makeProgress(WHITE, state);
      }
      /**
       * 0-15 の値を返す
       */
      static int progress16(int progress)
      {
	assert(progress >= 0);
	const int rank = progress / 8; // 適当
	return std::min(rank, 15);
      }
    private:
      int black_progress, white_progress;
    public:
      explicit Effect5x3(const NumEffectState& state) 
	: black_progress(makeProgress(BLACK, state)),
	  white_progress(makeProgress(WHITE, state))
      {
      }
      int blackProgress() const { return black_progress; }
      int whiteProgress() const { return white_progress; }
      int progress16() const
      {
	const int result = progress16(black_progress + white_progress);
	assert(result < 16);
	return result;
      }
      // 必要なもの
      int progress16AfterMove(const NumEffectState& state, Move move) const;
      void doSimpleMove(const NumEffectState& state,
			Position from, Position to,  int promote_mask);
      void doDropMove(const NumEffectState& state,Position to,Ptype ptype);
      void doCaptureMove(const NumEffectState& state,
			 Position from, Position to, 
			 Piece victim,int promote_mask);
    };
  }
}

#endif /* PROGRESS_EFFECT5X3_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
