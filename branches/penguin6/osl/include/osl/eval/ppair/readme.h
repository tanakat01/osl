/* readme.h
 */
#ifndef _README_H
#define _README_H

namespace osl
{
  namespace eval
  {
    /**
     * 駒の関係の評価関数.
     * - ppair::PiecePairRawEval 関係のみ
     * - ppair::PiecePairPieceEval PiecePairRawEval + PieceEval の点数を加えたもの
     * - ppair::EndGameEval PiecePairPieceEvalに終盤の補正をしたもの
     */
    namespace ppair
    {
    }
  }
}
#endif /* _README_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; coding:utf-8
// ;;; End:
