#ifndef _NTESUKI_PD_NTESUKI_RECORD_H
#define _NTESUKI_PD_NTESUKI_RECORD_H
#include "osl/ntesuki/pdNtesukiResult.h"
#include "osl/carray.h"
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
      static const int SIZE = 5;
      bool visited;

      class VisitLock
      {
	PdNtesukiRecord* record;
      public:
	VisitLock(PdNtesukiRecord* record): record(record)
	{
	}
	~VisitLock()
	{
	  record->visited = false;
	}
      };
    private:
      CArray<PdNtesukiResult, SIZE> elements;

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

    };
  }
}

#endif /* _NTESUKI_PD_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
