/* repetitionCounter.h
 */
#ifndef _RepetitionCounter_H
#define _RepetitionCounter_H

#include "osl/move.h"
#include "osl/state/hashEffectState.h"
#include "osl/stl/slist.h"
#include "osl/stl/vector.h"
#include "osl/sennichite.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>
namespace osl
{
  class RepetitionCounter;
  bool operator==(const RepetitionCounter& l, const RepetitionCounter& r);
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
    osl::vector<int> black_continuous_check;
    osl::vector<int> white_continuous_check;
  public:
    typedef osl::slist<int> list_t;

    RepetitionCounter();
    RepetitionCounter(const RepetitionCounter& c);
    explicit RepetitionCounter(const HashKey& initial);
    ~RepetitionCounter();
    
    /**
     * state の状態で move を(これから)指すことを記録
     */
    void push(const HashEffectState& state, Move move);
    void pop(const HashKey& last_key);
    const Sennichite isSennichite(const HashEffectState& state, Move move) const;
  private:
    const Sennichite isAlmostSennichiteUnsafe(const HashKey& key,
					      int first_move) const
    {
      assert(first_move >= 0);
      const int duration = (order - first_move) / 2;
      if (black_continuous_check.back() >= duration)
	return Sennichite::BLACK_LOSE();
      if (white_continuous_check.back() >= duration)
	return Sennichite::WHITE_LOSE();
      return Sennichite::DRAW();
    }    
  public:
    /**
     * このまま同形を繰り返したらどの結果になるかを返す
     */
    const Sennichite isAlmostSennichite(const HashKey& key) const
    {
      const int first_move = getFirstMove(key);
      if (first_move < 0)
	return Sennichite::NORMAL();
      return isAlmostSennichiteUnsafe(key, first_move);
    }    
    unsigned int countRepetition(const HashKey&) const;
    const list_t getRepetitions(const HashKey&) const;
    void printMatches(const HashKey& key) const;
    /**
     * key の手を最後に登録した指手番号.
     * @return 初めての局面では-1 
     */
    int getLastMove(const HashKey& key) const;
    /**
     * key の手を最初に登録した指手番号.
     * @return 初めての局面では-1 
     */
    int getFirstMove(const HashKey& key) const;
    int blackCheckCount() const { return black_continuous_check.back(); }
    int whiteCheckCount() const { return white_continuous_check.back(); }

    friend bool operator==(const RepetitionCounter& l, const RepetitionCounter& r);
  };

}

#endif /* _RepetitionCounter_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
