/* openingBookTracer.h
 */
#ifndef _OPENINGBOOKTRACER_H
#define _OPENINGBOOKTRACER_H

#include "osl/move.h"
#include "osl/stl/stack.h"

namespace osl
{
  namespace game_playing
  {
    /**
     * 定跡の追跡
     */
    class OpeningBookTracer
    {
    public:
      virtual ~OpeningBookTracer();
      /** 指した手に対応して状態を更新する． */
      virtual void update(Move)=0;
      /**
       * 良い手を探す．状態は更新しない．
       * @return 定跡をはずれたら Move::PASS()
       */
      virtual Move selectMove() const=0;
      virtual bool isOutOfBook() const=0;
      /**
       * 一手前の状態に戻す
       */
      virtual void popMove()=0;
    };

  } // namespace game_playing
} // namespace osl

#endif /* _OPENINGBOOKTRACER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
