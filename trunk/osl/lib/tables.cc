#include "osl/ptype.h"
#include "osl/direction.h"
#include "osl/addEffectTable.h"
#include "osl/effectPass.h"
#include "osl/liberty8Table.h"
#include "osl/hash.h"
#include "osl/pieceEval.h"
#include "osl/piecePairEval.h"
#include "osl/progress.h"
#include "osl/pathEncoding.h"
#include "osl/bitXmask.h"
#include "osl/boardBitMask.h"
#include "osl/moveSignature.h"
#include "osl/mtRandom.h"


namespace osl{
  boost::mt11213b mtRandom;

  const NumTable numTable;
  const BoardTable boardTable;
  const BoardBitMaskTable boardBitMaskTable;


  const DirectionTable directionTable;
  // ptypeTable depends on directionTable
  const PtypeTable ptypeTable;
// ptypeTable -> ptypeOToEffectPass
  const PtypeOToEffectPass ptypeOToEffectPass;
// ptypeTable,directionTable -> addEffectTable
  const AddEffectTable addEffectTable;
// directionTable , ptypeTable -> liberty8Table
  const Liberty8Table liberty8Table;

  const MoveSignatureTable moveSignatureTable;
  const HashGenTable hashGenTable;
  const PathEncodingTable pathEncodingTable;
  const PtypeEvalTable ptypeEvalTable;
  const PiecePairEvalTable piecePairEvalTable;
  const PtypeProgressTable ptypeProgressTable;
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
