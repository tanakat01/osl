#ifndef _NTESUKI_ID_NTESUKI_RECORD_H
#define _NTESUKI_ID_NTESUKI_RECORD_H
#include "osl/ntesuki/idNtesukiResult.h"
#include "osl/misc/carray.h"

namespace osl
{
  namespace ntesuki
  {
    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class IdNtesukiRecord
    {
    public:
      static const int SIZE = 5;

    private:
      CArray<IdNtesukiResult, SIZE> elements;

    public:
      IdNtesukiRecord();

      IdNtesukiResult& operator[](int i)
      {
	return elements[i];
      }

      IdNtesukiResult operator[](int i) const
      {
	return elements[i];
      }
    };
  }
}

#endif /* _NTESUKI_ID_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
