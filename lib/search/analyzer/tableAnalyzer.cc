/* tableAnalyzer.cc
 */
#include "osl/search/analyzer/tableAnalyzer.h"
#include "osl/search/analyzer/recordSet.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/eval/evalCompareLarger.h"
#include "osl/record/csa.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <set>
#include <list>

namespace osl
{
  namespace search
  {
    namespace analyzer
    {
    /**
     * TableAnalyzer private namespace.
     * 一般的な名前のクラスがあるので osl からは隠す
     * しかし機能が怪しくなったら，いつでも分離してテストできるように
     * 真面目に機能別にクラスを作る
     */ 
    namespace TA
    {
      struct MoveList : public std::list<SearchMove>
      {
      };

      void makeBestMoveList(const SimpleHashRecord *record,
			    MoveList& moves, RecordSet& dejavu)
      {
	while (true)
	{
	  if (! record)
	    return;
	  const SearchMove best_move = record->bestMove;
	  if ((! best_move.validMove())
	      || (dejavu.find(record) != dejavu.end()))
	    return;
	  moves.push_back(best_move); // 自玉詰の情報は MOVE_INVALID だが記録する
	  if (best_move.getMove().isPass())
	    return;
	  dejavu.insert(record);
	  record = best_move.record;
	}
      }

      const int INVALID_VALUE = -1; // FIXME: 検出用 とりあえず奇数
      struct MoveEntry 
      {
	Move best_move;
	Move next_best_move;
	int upper_bound, lower_bound;
	int upper_limit, lower_limit;
	const SimpleHashRecord *record;
	MoveEntry(Move b, const SimpleHashRecord *r) 
	  : best_move(b), upper_bound(INVALID_VALUE), lower_limit(INVALID_VALUE),
	    record(r)
	{
	  if (record)
	  {
	    next_best_move = record->bestMove.getMove();
	    upper_limit = record->upperLimit;
	    if (upper_limit > 0)
	      upper_bound = record->upperBound;
	    lower_limit = record->lowerLimit;
	    if (lower_limit > 0)
	      lower_bound = record->lowerBound;
	  }
	}
      };
      template <Player P>
      struct MoveMap 
	: public std::multimap<int,MoveEntry,eval::EvalCompareLarger<P> > 
      {
      };

      template <Player P>
      struct TopLevelAnalyzer
      {
	const SimpleHashTable *table;
	typedef MoveMap<P> map_t;
	map_t sorter;
	int num_print_moves;
	std::ostream& os;

	TopLevelAnalyzer(const SimpleHashTable *t, int num, std::ostream& o) 
	  : table(t), num_print_moves(num), os(o)
	{
	}
	void examineAll(const SimpleHashRecord *record);
	void showMoves();
      };

    } // namespace TA
  } // namespace analyzer
  } // namespace search
} // namespace osl

template <osl::Player P>
void osl::search::analyzer::TA::TopLevelAnalyzer<P>::
showMoves()
{
  int num_printed = 0;
  for (typename map_t::const_iterator p=sorter.begin(); 
       (p!=sorter.end())&&(num_printed < num_print_moves); ++p, ++num_printed)
  {
    os 
#if 0
      << std::setw(5) << p->first << " "
#endif
      << "[" 
      << std::setw(5) << p->second.lower_bound << "(" 
      << std::setw(4) << p->second.lower_limit << ") < " 
      << std::setw(5) << p->second.upper_bound << "("
      << std::setw(4) << p->second.upper_limit << ") " 
      << "] \t";
    csaShow(os, p->second.best_move);
    os << " ";
    // csaShow(os, p->second.next_best_move);
    MoveList best_moves;
    RecordSet dejavu;
    makeBestMoveList(p->second.record, best_moves, dejavu);
    for (MoveList::const_iterator p=best_moves.begin(); 
	 p!=best_moves.end(); ++p)
    {
      if (! p->getMove().isPass())
      {
	csaShow(os, p->getMove());
	os << " "; // << p->getLogProb() << " ";
      }
      else if (p->getLogProb() < SearchTable::CheckmateSpecialDepth)
      {
	os << "*";		// 取り合い
      }
      else
      {
	os << "CHECKMATE";
      }
    }
    os << "\n";
  }
}

template <osl::Player P>
void osl::search::analyzer::TA::TopLevelAnalyzer<P>::
examineAll(const SimpleHashRecord *record)
{
  assert(record);
  const SearchMoveSet& moves = record->moves;
  for (SearchMoveSet::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    const SearchMove& cur_move = *p;
    /** 表に登録されていたかどうかの判定に使っている */
    int value=INVALID_VALUE;
    const SimpleHashRecord *next_record = cur_move.record;
    if (cur_move.getMove() == record->bestMove.getMove())
    {
      if (next_record && next_record->hasUpperBound(1))
	value = next_record->upperBound+EvalTraits<P>::delta*2;
    }
    else
    {
      // P の着手後なので Lower_bound が P にとっての Upper_bound
      if (next_record && next_record->hasLowerBound(1))
	value = next_record->lowerBound;
    }
    if (value != INVALID_VALUE)
      sorter.insert(std::make_pair
		    (value, MoveEntry(cur_move.getMove(), next_record)));
  }
  showMoves();
}
  
osl::search::analyzer::
TableAnalyzer::TableAnalyzer(const SimpleHashTable& t, std::ostream& o) 
  : table(t), os(o)
{
}
osl::search::analyzer::
TableAnalyzer::~TableAnalyzer()
{
}
  
void osl::search::analyzer::
TableAnalyzer::examineTopLevel(const HashKey& key, int num_print_moves) const
{
  os << "analysis of root node\n";
  const SimpleHashRecord *record = table.find(key);
  if (! record)
  {
    os << "record not found\n";
    return;
  }

  if (record->lowerLimit == SearchTable::CheckmateSpecialDepth)
  {
    if (! record->bestMove.getMove().isPass())
      os << "win by checkmate " << record->bestMove.getMove() << "\n";
    else
      os << "lose by checkmate\n";
  }
  else
  {
    if (key.getTurn() == BLACK)
    {
      TA::TopLevelAnalyzer<BLACK> helper(&table, num_print_moves, os);
      helper.examineAll(record);
    }
    else
    {
      TA::TopLevelAnalyzer<WHITE> helper(&table, num_print_moves, os);
      helper.examineAll(record);
    }
  }
}
void osl::search::analyzer::
TableAnalyzer::examineUpperBounds(const HashKey& key, int num_print_moves) const
{
  os << "analysis of a node after the best move\n";
  const SimpleHashRecord *record = table.find(key);
  if (! record)
  {
    os << "record not found\n";
    return;
  }

  if (key.getTurn() == BLACK)
  {
    TA::TopLevelAnalyzer<BLACK> helper(&table, num_print_moves, os);
    helper.examineAll(record);
  }
  else
  {
    TA::TopLevelAnalyzer<WHITE> helper(&table, num_print_moves, os);
    helper.examineAll(record);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
