#include "osl/trace.h"
OSL_TRACE;

#include "osl/ptype.h"
#include "osl/direction.h"
#include "osl/liberty8Table.h"
#include "osl/pieceEval.h"
#include "osl/hash.h"

#include "osl/addEffectTable.h"
#include "osl/effectPass.h"
#include "osl/piecePairEval.h"
#include "osl/progress.h"
#include "osl/pathEncoding.h"
#include "osl/bitXmask.h"
#include "osl/boardBitMask.h"
#include "osl/moveSignature.h"

#include "osl/centering3x3.h"
#include "osl/neighboring8.h"


namespace osl{
  const NumTable numTable;
  const BoardTable boardTable;
  const BoardBitMaskTable boardBitMaskTable;

  const DirectionTable directionTable;
  // ptypeTable depends on directionTable
  const PtypeTable ptypeTable;
// directionTable , ptypeTable -> liberty8Table
  const Liberty8Table liberty8Table;

  const PtypeEvalTable ptypeEvalTable;
  const HashGenTable hashGenTable;
// ptypeTable -> ptypeOToEffectPass
  const PtypeOToEffectPass ptypeOToEffectPass;
// ptypeTable,directionTable -> addEffectTable
  const AddEffectTable addEffectTable;

  const MoveSignatureTable moveSignatureTable;
  const PathEncodingTable pathEncodingTable;
  const PiecePairEvalTable piecePairEvalTable;
  const PtypeProgressTable ptypeProgressTable;

  const Centering3x3::Table Centering3x3::table;
  const Neighboring8::Table Neighboring8::table;
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
