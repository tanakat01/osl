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
  enum Sennichite { NORMAL, DRAW, BLACK_LOSE, WHITE_LOSE };
  /**
   * 千日手の検出.
   * 連続王手の千日手(同一局面の最初と4回目の間の一方の指し手が王手のみだった場合)は、連続王手をかけていたほうが負け。
   * http://www.computer-shogi.org/wcsc14/youryou.html
   */
  class RepetitionCounter
  {
    class Table;
    boost::scoped_ptr<Table> table;
    int order;
    int black_continuous_check;
    int white_continuous_check;
  public:
    typedef osl::slist<unsigned int> list_t;

    RepetitionCounter();
    explicit RepetitionCounter(const HashKey& initial);
    ~RepetitionCounter();
    
    /**
     * state の状態で move を(これから)指すことを記録
     */
    void push(const HashEffectState& state, Move move);
    void pop();
    Sennichite isSennichite(const HashEffectState& state, Move move) const;
    unsigned int countRepetition(const HashKey&) const;
    list_t getRepetitions(const HashKey&) const;
    void printMatches(const HashKey& key) const;
    /**
     * key の手を最後に登録した指手番号.
     * @return 初めての局面では-1 
     */
    int getLastMove(const HashKey& key) const;
    int getFirstMove(const HashKey& key) const;
    int blackCheckCount() const { return black_continuous_check; }
    int whiteCheckCount() const { return white_continuous_check; }
  };

}

#endif /* _RepetitionCounter_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
