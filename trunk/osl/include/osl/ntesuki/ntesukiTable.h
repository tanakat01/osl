#ifndef _NTESUKI_TABLE_H
#define _NTESUKI_TABLE_H
#include "osl/generalSimpleHashTable.h"

namespace osl
{
  namespace ntesuki
  {
    struct NtesukiRecord;

    class NtesukiTable : private GeneralSimpleHashTable<NtesukiRecord>
    {
    private:
      bool verbose;
      
    public:
      /**
       * @param capacity 表に保持する最大局面
       */
      explicit NtesukiTable(unsigned int capacity=20000000, 
			      bool verbose=false);
      ~NtesukiTable();

      using GeneralSimpleHashTable <NtesukiRecord>::clear;
      using GeneralSimpleHashTable <NtesukiRecord>::allocate;
      /**
       * 表を探す．新たに登録する事はない
       * @return 存在しなければ0
       *   そうでなければ内部で確保した場所へのポインタ
       *   (間違っても delete しないこと)
       */
      using GeneralSimpleHashTable <NtesukiRecord>::find;

      using GeneralSimpleHashTable <NtesukiRecord>::size;
      using GeneralSimpleHashTable <NtesukiRecord>::capacity;
      bool isVerbose() const;
    };
  }
}

#endif /* _NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
