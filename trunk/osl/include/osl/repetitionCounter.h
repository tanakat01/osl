/* repetitionCounter.h
 */
#ifndef _RepetitionCounter_H
#define _RepetitionCounter_H

#include "osl/move.h"
#include "osl/hashEffectState.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  class HashKey;
  class RepetitionCounter
  {
    class Table;
    boost::scoped_ptr<Table> table;
  public:
    struct MoveInfo
    {
      /**
       * 4回表れた時に負けになるかどうか
       */
      bool blackWillLose;
      bool whiteWillLose;
      MoveInfo(Move, const SimpleState&);
      explicit MoveInfo(bool b=false, bool w=false)
	: blackWillLose(b), whiteWillLose(w)
      {
      }
    };

    RepetitionCounter();
    ~RepetitionCounter();
    
    /**
     * state の状態で move を(これから)指すことを記録
     */
    void push(size_t order, const HashEffectState& state, Move move);
    size_t countRepetition(const HashKey&) const;
    void printOrders(const HashKey& key) const;
  };
}

#endif /* _RepetitionCounter_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
