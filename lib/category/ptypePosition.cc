/* ptypePosition.cc
 */
#include "osl/category/ptypePosition.h"

const osl::CArray<short,32*256*256> osl::category::PtypePositionTable::prob={{
#include "../lib/category/ptypePositionTable.txt"
}};


/* ------------------------------------------------------------------------- */
