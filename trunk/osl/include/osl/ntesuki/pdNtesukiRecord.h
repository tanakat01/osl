#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/misc/carray.h"
#include "osl/state/hashEffectState.h"
#include "osl/container/moveVector.h"
#include "osl/pathEncoding.h"
#include <iostream>

namespace osl
{
  namespace ntesuki
  {

    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class PdNtesukiRecord
    {
    public:
      static const unsigned int SIZE = 3;

      /* ----------------------------------------------------------------------
       * Visit Lock 関係開始
       * ----------------------------------------------------------------------
       */
      class VisitLock
      {
	PdNtesukiRecord* record;
	const char *file;
	int line;
	HashEffectState const&state;
      public:
	VisitLock(PdNtesukiRecord* record, const char *file = NULL, int line = 0,
		  HashEffectState const& state)
	  : record(record), file(file), line(line), state(state)
	{
	  if (record->isVisited())
	  {
	    std::cerr << "assertion: record->isVisited() failed\n"
		      << "in PdNtesukiRecord::VisitLock\n";
	    std::cerr << "state\n" << state
		      << state.getHash() << "\n";
	    if (file)
	      std::cerr << "called from: " << file << "\tline " << line << "\n";
	    abort();
	  }
	  record->setVisited();
	}
	~VisitLock()
	{
	  if (!record->isVisited())
	  {
	    std::cerr << "assertion: !record->isVisited() failed\n"
		      << "in PdNtesukiRecord::~VisitLock\n";
	    std::cerr << "state\n" << state
		      << state.getHash() << "\n";
	    if (file)
	      std::cerr << "called from: " << file << "\tline " << line << "\n";
	    abort();

	  }
	  record->resetVisited();
	}
      };

      class UnVisitLock
      {
	PdNtesukiRecord* record;
	const char *file;
	int line;
	HashEffectState const&state;
      public:
	UnVisitLock(PdNtesukiRecord* record, const char *file = NULL, int line = 0,
		    HashEffectState const& state)
	  : record(record), file(file), line(line), state(state)
	{
	  if (!record->isVisited())
	  {
	    std::cerr << "assertion: !record->isVisited() failed\n"
		      << "in PdNtesukiRecord::UnVisitLock\n";
	    std::cerr << "state\n" << state
		      << state.getHash() << "\n";
	    if (file)
	      std::cerr << "called from: " << file << "\tline " << line << "\n";
	    abort();
	  }
	  record->resetVisited();
	}
	~UnVisitLock()
	{
	  if (record->isVisited())
	  {
	    std::cerr << "assertion: record->isVisited() failed\n"
		      << "in PdNtesukiRecord::~UnVisitLock\n";
	    std::cerr << "state\n" << state
		      << state.getHash() << "\n";
	    if (file)
	      std::cerr << "called from: " << file << "\tline " << line << "\n";
	    abort();

	  }
	  record->setVisited();
	}
      };

      /* ----------------------------------------------------------------------
       * Visit Lock 関係終
       * ----------------------------------------------------------------------
       */
    private:
      CArray<PdNtesukiResult, SIZE> elements;
      bool visited;
      PathEncoding path;
      PdNtesukiRecord();

    public:
      Position lastTo;
    private:
      Move bestMove;

    public:
      /** root からの最短パスの距離 */
      unsigned short distance;
      HashKey key;
      
      MoveVector moves_checkmate, moves_ntesuki;

      PdNtesukiRecord(const Position& last_to, signed short distance,
		      const HashKey& key);

      PdNtesukiResult& operator[](int i)
      {
	return elements[i];
      }

      PdNtesukiResult operator[](int i) const
      {
	return elements[i];
      }

      bool isVisited() const { return visited; }

      void setVisited()
      {
	check_assert (!visited);
	visited = true;
      }

      void resetVisited()
      {
	check_assert (visited);
	visited = false;
      }

      bool needMoveGeneration(int passLeft) const
      {
	return (0 == passLeft) ?
	  moves_checkmate.empty() : moves_ntesuki.empty();
      }

      void setPath(const PathEncoding& p)
      {
	path = p;
      }

      PathEncoding getPath() const
      {
	return path;
      }

      void setBestMove(const Move& m)
      {
#if 0
	std::cerr << "setBestMove\n "
		  << key << "\n "
		  << m << "\n";
	if (m.isValid())
	  std::cerr << " " << key.newHashWithMove(m) << "\n";
#endif
	bestMove = m;
      }

      Move getBestMove() const
      {
	return bestMove;
      }
    };
  }
}

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
