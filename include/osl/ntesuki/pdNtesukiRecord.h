#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/carray.h"
#include "osl/checkmate/checkAssert.h"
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

      class VisitLock
      {
	PdNtesukiRecord* record;
      public:
	VisitLock(PdNtesukiRecord* record): record(record)
	{
	  check_assert (!record->isVisited());
	  record->setVisited();
	}
	~VisitLock()
	{
	  check_assert (record->isVisited()||std::cerr << record << "\n");
	  record->resetVisited();
	}
      };
    private:
      CArray<PdNtesukiResult, SIZE> elements;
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
