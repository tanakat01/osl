/* repetitionCounter.h
 */
#ifndef _RepetitionCounter_H
#define _RepetitionCounter_H

#include "osl/move.h"
#include "osl/hashEffectState.h"
#include "osl/stl/slist.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>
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
      MoveInfo(Move, const HashEffectState&);
      explicit MoveInfo(bool b=false, bool w=false)
	: blackWillLose(b), whiteWillLose(w)
      {
      }
      void setInfo(Move, const HashEffectState&, bool debug=false);
    };
    typedef std::pair<MoveInfo,size_t> pair_t;
    typedef osl::slist<pair_t> list_t;

    RepetitionCounter();
    ~RepetitionCounter();
    
    /**
     * state の状態で move を(これから)指すことを記録
     */
    void push(size_t order, const HashEffectState& state, Move move);
    size_t countRepetition(const HashKey&) const;
    list_t getRepetitions(const HashKey&) const;
    void printMatches(const HashKey& key) const;
    MoveInfo getLastMoveInfo(const HashKey& key) const;
  };

  inline bool operator==(const RepetitionCounter::MoveInfo& l, 
			 const RepetitionCounter::MoveInfo& r)
  {
    return (l.blackWillLose == r.blackWillLose)
      && (l.whiteWillLose == r.whiteWillLose);
  }
  std::ostream& operator<<(std::ostream&, const RepetitionCounter::MoveInfo& l);
}

#endif /* _RepetitionCounter_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
