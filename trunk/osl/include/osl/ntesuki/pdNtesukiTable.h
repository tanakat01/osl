#ifndef _PD_NTESUKI_TABLE_H
#define _PD_NTESUKI_TABLE_H
#include "osl/generalSimpleHashTable.h"

namespace osl
{
  namespace ntesuki
  {
    struct PdNtesukiRecord;

    class PdNtesukiTable : private GeneralSimpleHashTable<PdNtesukiRecord>
    {
    private:
      bool verbose;
      
    public:
      typedef PdNtesukiRecord record_t;
      /**
       * @param capacity 表に保持する最大局面
       */
      explicit PdNtesukiTable(unsigned int capacity=20000000, 
			      bool verbose=false);
      ~PdNtesukiTable();

      using GeneralSimpleHashTable <PdNtesukiRecord>::clear;
      using GeneralSimpleHashTable <PdNtesukiRecord>::allocate;
      /**
       * 表を探す．新たに登録する事はない
       * @return 存在しなければ0
       *   そうでなければ内部で確保した場所へのポインタ
       *   (間違っても delete しないこと)
       */
      using GeneralSimpleHashTable <PdNtesukiRecord>::find;

      using GeneralSimpleHashTable <PdNtesukiRecord>::size;
      using GeneralSimpleHashTable <PdNtesukiRecord>::capacity;
      bool isVerbose() const;
    };
  }
}

#endif /* _PD_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
