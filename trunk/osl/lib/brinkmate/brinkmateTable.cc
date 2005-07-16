/* brinkmateTable.cc
 */
#include "osl/brinkmate/brinkmateTable.h"
#include "osl/container/generalSimpleHashTable.tcc"

namespace osl
{
  template class container::GeneralSimpleHashTable<brinkmate::BrinkmateRecord>;
} // namespace osl

osl::brinkmate::
BrinkmateTable::BrinkmateTable(Player a) : attacker(a)
{
}

osl::brinkmate::
BrinkmateTable::~BrinkmateTable()
{
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
