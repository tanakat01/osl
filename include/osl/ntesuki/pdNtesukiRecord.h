#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/carray.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/hashEffectState.h"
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
      static const unsigned int SIZE = 5;

      /* ----------------------------------------------------------------------
       * Visit Lock 関係開始
       * ----------------------------------------------------------------------
       */
      class VisitLock
      {
	PdNtesukiRecord* record;
	char *file;
	int line;
	HashEffectState const&state;
      public:
	VisitLock(PdNtesukiRecord* record, char *file = NULL, int line = 0,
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
	char *file;
	int line;
	HashEffectState const&state;
      public:
	UnVisitLock(PdNtesukiRecord* record, char *file = NULL, int line = 0,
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
      CArray<PdNtesukiResult, SIZE> notloopVal;
      bool visited;

    public:
      PdNtesukiRecord();

      PdNtesukiResult& operator[](int i)
      {
	return elements[i];
      }

      PdNtesukiResult operator[](int i) const
      {
	return elements[i];
      }

      PdNtesukiResult& notloop(int i)
      {
	return notloopVal[i];
      }

      PdNtesukiResult notloop(int i) const
      {
	return notloopVal[i];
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

    };
  }
}

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
