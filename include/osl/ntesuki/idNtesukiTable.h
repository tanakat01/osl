#ifndef _ID_NTESUKI_TABLE_H
#define _ID_NTESUKI_TABLE_H
#include "osl/container/generalSimpleHashTable.h"

namespace osl
{
  namespace ntesuki
  {
    struct IdNtesukiRecord;

    class IdNtesukiTable : private GeneralSimpleHashTable<IdNtesukiRecord>
    {
    private:
      bool verbose;
      
    public:
      /**
       * @param capacity 表に保持する最大局面
       */
      explicit IdNtesukiTable(unsigned int capacity=20000000, 
			      bool verbose=false);
      ~IdNtesukiTable();

      using GeneralSimpleHashTable <IdNtesukiRecord>::clear;
      using GeneralSimpleHashTable <IdNtesukiRecord>::allocate;
      /**
       * 表を探す．新たに登録する事はない
       * @return 存在しなければ0
       *   そうでなければ内部で確保した場所へのポインタ
       *   (間違っても delete しないこと)
       */
      using GeneralSimpleHashTable <IdNtesukiRecord>::find;

      using GeneralSimpleHashTable <IdNtesukiRecord>::size;
      using GeneralSimpleHashTable <IdNtesukiRecord>::capacity;
      bool isVerbose() const;
    };
  }
}

#endif /* _ID_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
