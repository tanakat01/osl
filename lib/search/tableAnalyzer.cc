/* tableAnalyzer.cc
 */
#include "osl/search/tableAnalyzer.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/generateAllMoves.h"
#include "osl/moveVector.h"
#include "osl/storeMoveAction.h"
#include "osl/applyMove.h"
#include "osl/evalCompareLarger.h"
#include "osl/moveLogProb.h"
#include "osl/doUndoMoveStack.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <set>
#include <list>

namespace osl
{
  namespace search
  {
    typedef std::set<HashKey> KeySet;

    /**
     * TableAnalyzer private namespace.
     * 一般的な名前のクラスがあるので osl からは隠す
     * しかし機能が怪しくなったら，いつでも分離してテストできるように
     * 真面目に機能別にクラスを作る
     */ 
    namespace TA
    {
      MoveLogProb getBestMove(const SimpleHashTable& table, HashEffectState& state)
      {
	const SimpleHashRecord *record = table.find(state.getHash());

	if (record)
	  return record->bestMove;
	return MoveLogProb();
      }

      struct MoveList : public std::list<MoveLogProb>
      {
      };

      void getBestMoveListAfterMove(const SimpleHashTable& table, 
				    HashEffectState& state, 
				    MoveList& moves, Move m, KeySet& dejavu)
      {
	DoUndoMoveStack<HashEffectState> locks;
	while (true)
	{
	  assert(state.isValidMove(m, true));
	  locks.push(state, m);

	  const MoveLogProb bestMove = getBestMove(table, state);
	  if ((! bestMove.validMove())
	      || (dejavu.find(state.getHash()) != dejavu.end()))
	    return;
	  moves.push_back(bestMove); // 自玉詰の情報は MOVE_INVALID だが記録する
	  if (! bestMove.getMove())
	    return;
	  dejavu.insert(state.getHash());
	  m = bestMove.getMove();
	}
      }

      struct MoveEntry 
      {
	Move bestMove;
	Move nextBestMove;
	MoveEntry(Move b, Move n) : bestMove(b), nextBestMove(n)
	{
	}
      };
      template <Player P>
      struct MoveMap 
	: public std::multimap<int,MoveEntry,EvalCompareLarger<P> > 
      {
      };

      struct LookUpTableCommens
      {
	HashEffectState& state;
	const SimpleHashTable *table;
	Move *bestMove;
	int *value;
	bool *unexamined;

	LookUpTableCommens(HashEffectState& s,
			   const SimpleHashTable *t, Move *m, int *v, bool *u)
	  : state(s), table(t), bestMove(m), value(v), unexamined(u)
	{
	  *unexamined = false;
	}
      };
    
      struct LookUpTableBestMove : public LookUpTableCommens
      {
	const int delta;

	LookUpTableBestMove(HashEffectState& s,
			    const SimpleHashTable *t, Move *m, int *v, bool *u, int d)
	  : LookUpTableCommens(s, t, m, v, u),
	    delta(d)
	{
	}
	void operator()(Position to);
      };
    
      void LookUpTableBestMove::operator()(Position to)
      {
	const SimpleHashRecord *record = table->find(state.getHash());
	if (record && record->hasUpperBound(1))
	{
	  *bestMove = record->bestMove.getMove();
	  *value = record->upperBound+delta;
	}
	else
	  *unexamined = true;
      }

      struct LookUpTable : public LookUpTableCommens
      {
	LookUpTable(HashEffectState& s, 
		    const SimpleHashTable *t, Move *m, int *v, bool *u)
	  : LookUpTableCommens(s, t, m, v, u)
	{
	}
	void operator()(Position to);
      };
    
      void LookUpTable::operator()(Position to)
      {
	const SimpleHashRecord *record = table->find(state.getHash());
	// P の着手後なので LowerBound が P にとっての UpperBound
	if (record && record->hasLowerBound(1))
	{
	  *bestMove = record->bestMove.getMove();
	  *value = record->lowerBound;
	}
	else 
	{
	  // error 候補
	  const int myKingIndex=ptypeTable.getKingIndex(alt(state.getTurn()));
	  const Position myKingPosition
	    = getPosition(state.getPieceOf(myKingIndex));
	  if (state.hasEffectBy(state.getTurn(),myKingPosition))
	    return;
	  *unexamined = true;
	}
      }

      template <Player P>
      struct TopLevelAnalyzer
      {
	const SimpleHashTable *table;
	typedef MoveMap<P> map_t;
	MoveVector unexaminedMoves;
	map_t sorter;
	int numBestMoves;
	Move curMove;
	std::ostream& os;

	TopLevelAnalyzer(const SimpleHashTable *t, int num, std::ostream& o) 
	  : table(t), numBestMoves(num), os(o)
	{
	}
	void examineAll(HashEffectState& state, const MoveVector& moves, const Move bestMove);
      };

      template <Player P>
      void TopLevelAnalyzer<P>::
      examineAll(HashEffectState& state, const MoveVector& moves, const Move bestMove)
      {
	for (size_t i=0; i<moves.size(); ++i)
	{
	  const Move curMove = moves[i];

	  /** 表に登録されていたかどうかの判定に使っている */
	  Move nextBestMove=MOVE_INVALID;
	  int value;
	  /** 表になくかつ合法手 */
	  bool dangerouslyUnexamined; 

	  if (curMove == bestMove){
	    LookUpTableBestMove lookUpTableBestMove(state, table, &nextBestMove, 
						    &value, &dangerouslyUnexamined,
						    EvalTraits<P>::delta*2);
	    ApplyMove<P>::doUndoMove
	      (state, moves[i], lookUpTableBestMove);
	  }
	  else{
	    LookUpTable lookUpTable(state, table, 
				    &nextBestMove, &value, &dangerouslyUnexamined);
	    ApplyMove<P>::doUndoMove(state, moves[i], lookUpTable);
	  }
	  if (nextBestMove)
	    sorter.insert(std::make_pair
			  (value, 
			   MoveEntry(curMove, nextBestMove)));

	  if (dangerouslyUnexamined)
	    unexaminedMoves.push_back(curMove);
	}

	if (bestMove && (sorter.begin()->second.bestMove != bestMove))
	{
	  os << "possible search bug\n";
	  os << sorter.begin()->second.bestMove 
	     << " != " << bestMove << "\n";
	  os << state;
	}
      
	int numPrinted = 0;
	for (typename map_t::const_iterator p=sorter.begin(); 
	     (p!=sorter.end())&&(numPrinted < numBestMoves); ++p, ++numPrinted)
	{
	  os << p->first << "\t";
	  csaShow(os, p->second.bestMove);
	  os << "\t";
	  // csaShow(os, p->second.nextBestMove);
	  MoveList bestMoves;
	  KeySet dejavu;
	  getBestMoveListAfterMove(*table, state, bestMoves, p->second.bestMove,
				   dejavu);
	  for (MoveList::const_iterator p=bestMoves.begin(); p!=bestMoves.end(); ++p)
	  {
	    if (p->getMove())
	    {
	      csaShow(os, p->getMove());
	      os << " "; // << p->getLogProb() << " ";
	    }
	    else
	      os << "CHECKMATE";
	  }
	  os << "\n";
	}

	if (unexaminedMoves.size())
	{
	  os << "possible move generation failure ";
	  for (size_t i=0; i<unexaminedMoves.size(); ++i)
	  {
	    csaShow(os, unexaminedMoves[i]);
	    os << " ";
	  }
	  os << "\n";
	}
      }
    } // namespace TA
  

    TableAnalyzer::TableAnalyzer(const SimpleHashTable& t, std::ostream& o) 
      : table(t), os(o)
    {
    }
    TableAnalyzer::~TableAnalyzer()
    {
    }
  
    void TableAnalyzer::examineTopLevel(HashEffectState& state, int numBestMoves) const
    {
      os << "analysis of root node\n";
      const MoveLogProb bestMove = TA::getBestMove(table, state);
      MoveVector moves;
      {
	StoreMoveAction store(moves);
	GenerateAllMoves<HashEffectState::simple_board_t, StoreMoveAction>::
	  generateMoves(state.getTurn(),state,store);
      }
      if (state.getTurn() == BLACK)
      {
	TA::TopLevelAnalyzer<BLACK> helper(&table, numBestMoves, os);
	helper.examineAll(state, moves, bestMove.getMove());
      }
      else
      {
	TA::TopLevelAnalyzer<WHITE> helper(&table, numBestMoves, os);
	helper.examineAll(state, moves, bestMove.getMove());
      }
    }
    void TableAnalyzer::examineUpperBounds(HashEffectState& state, int numBestMoves) const
    {
      os << "analysis of a node after the best move\n";
      MoveVector moves;
      {
	StoreMoveAction store(moves);
	GenerateAllMoves<HashEffectState::simple_board_t, StoreMoveAction>::
	  generateMoves(state.getTurn(),state,store);
      }
      const Move bestMove = MOVE_INVALID;
      if (state.getTurn() == BLACK)
      {
	TA::TopLevelAnalyzer<BLACK> helper(&table, numBestMoves, os);
	helper.examineAll(state, moves, bestMove);
      }
      else
      {
	TA::TopLevelAnalyzer<WHITE> helper(&table, numBestMoves, os);
	helper.examineAll(state, moves, bestMove);
      }
    }
  } // namespace search
} // namespace osl

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
