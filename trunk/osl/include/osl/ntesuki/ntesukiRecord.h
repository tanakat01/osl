#ifndef _NTESUKI_NTESUKI_RECORD_H
#define _NTESUKI_NTESUKI_RECORD_H
#include "osl/ntesuki/ntesukiResult.h"
#include "osl/carray.h"

namespace osl
{
  namespace ntesuki
  {
    /**
     * ある局面について，その局面を n手すきで探索した場合の
     * 結果を保持しておくクラス
     */
    class NtesukiRecord
    {
    public:
      static const int SIZE = 5;

    private:
      CArray<NtesukiResult, SIZE> elements;

    public:
      NtesukiRecord();

      NtesukiResult& operator[](int i)
      {
	return elements[i];
      }

      NtesukiResult operator[](int i) const
      {
	return elements[i];
      }
    };
  }
}

#endif /* _NTESUKI_NTESUKI_RECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
