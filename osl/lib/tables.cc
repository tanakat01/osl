#include "osl/ptype.h"
#include "osl/direction.h"
#include "osl/addEffectTable.h"
#include "osl/effectPass.h"
#include "osl/liberty8Table.h"

namespace osl{
  PtypeTable ptypeTable;
  DirectionTable directionTable;
// ptypeTable -> ptypeOToEffectPass
  PtypeOToEffectPass ptypeOToEffectPass;
// ptypeTable,directionTable -> addEffectTable
  AddEffectTable addEffectTable;
// directionTable , ptypeTable -> liberty8Table
  Liberty8Table liberty8Table;
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
