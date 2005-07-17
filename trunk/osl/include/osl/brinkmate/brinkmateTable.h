/* brinkmateTable.h
 */
#ifndef OSL_BRINKMATE_BRINKMATETABLE_H
#define OSL_BRINKMATE_BRINKMATETABLE_H

#include "osl/brinkmate/brinkmateRecord.h"
#include "osl/container/generalSimpleHashTable.h"

namespace osl
{
  namespace brinkmate
  {
    class BrinkmateTable : public GeneralSimpleHashTable<BrinkmateRecord>
    {
    public:
      const Player attacker;

      explicit BrinkmateTable(Player, size_t);
      ~BrinkmateTable();
    };
    
  } // namespace brinkmate
} // namespace osl


#endif /* OSL_BRINKMATE_BRINKMATETABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
