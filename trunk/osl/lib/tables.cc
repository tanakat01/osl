#include "osl/ptype.h"
#include "osl/direction.h"
#include "osl/liberty8Table.h"
#include "osl/pieceTable.h"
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

namespace osl
{
  /** y 座標に対応した進行度の係数、最初は0 (使用しない)*/
  const osl::CArray<int,10> osl::PtypeProgressTable::yVals =
  {
    0,4,4,4,3,2,1,0,0,0
  };

  const CArray<Offset,DIRECTION_SIZE> DirectionTable::offsets = { {
    DirectionTraits<static_cast<Direction>(0)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(1)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(2)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(3)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(4)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(5)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(6)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(7)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(8)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(9)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(10)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(11)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(12)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(13)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(14)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(15)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(16)>::blackOffset(),
    DirectionTraits<static_cast<Direction>(17)>::blackOffset()
  } };
  const CArray<int,DIRECTION_SIZE> DirectionTable::dxs = { {
    DirectionTraits<static_cast<Direction>(0)>::blackDx,
    DirectionTraits<static_cast<Direction>(1)>::blackDx,
    DirectionTraits<static_cast<Direction>(2)>::blackDx,
    DirectionTraits<static_cast<Direction>(3)>::blackDx,
    DirectionTraits<static_cast<Direction>(4)>::blackDx,
    DirectionTraits<static_cast<Direction>(5)>::blackDx,
    DirectionTraits<static_cast<Direction>(6)>::blackDx,
    DirectionTraits<static_cast<Direction>(7)>::blackDx,
    DirectionTraits<static_cast<Direction>(8)>::blackDx,
    DirectionTraits<static_cast<Direction>(9)>::blackDx,
    DirectionTraits<static_cast<Direction>(10)>::blackDx,
    DirectionTraits<static_cast<Direction>(11)>::blackDx,
    DirectionTraits<static_cast<Direction>(12)>::blackDx,
    DirectionTraits<static_cast<Direction>(13)>::blackDx,
    DirectionTraits<static_cast<Direction>(14)>::blackDx,
    DirectionTraits<static_cast<Direction>(15)>::blackDx,
    DirectionTraits<static_cast<Direction>(16)>::blackDx,
    DirectionTraits<static_cast<Direction>(17)>::blackDx
  } };
  const CArray<int,DIRECTION_SIZE> DirectionTable::dys = { {
    DirectionTraits<static_cast<Direction>(0)>::blackDy,
    DirectionTraits<static_cast<Direction>(1)>::blackDy,
    DirectionTraits<static_cast<Direction>(2)>::blackDy,
    DirectionTraits<static_cast<Direction>(3)>::blackDy,
    DirectionTraits<static_cast<Direction>(4)>::blackDy,
    DirectionTraits<static_cast<Direction>(5)>::blackDy,
    DirectionTraits<static_cast<Direction>(6)>::blackDy,
    DirectionTraits<static_cast<Direction>(7)>::blackDy,
    DirectionTraits<static_cast<Direction>(8)>::blackDy,
    DirectionTraits<static_cast<Direction>(9)>::blackDy,
    DirectionTraits<static_cast<Direction>(10)>::blackDy,
    DirectionTraits<static_cast<Direction>(11)>::blackDy,
    DirectionTraits<static_cast<Direction>(12)>::blackDy,
    DirectionTraits<static_cast<Direction>(13)>::blackDy,
    DirectionTraits<static_cast<Direction>(14)>::blackDy,
    DirectionTraits<static_cast<Direction>(15)>::blackDy,
    DirectionTraits<static_cast<Direction>(16)>::blackDy,
    DirectionTraits<static_cast<Direction>(17)>::blackDy
  } };
}

namespace osl
{
  const PieceTable Piece_Table;
  const BoardTable Board_Table;
  const BoardBitMaskTable Board_Bit_Mask_Table;

  const DirectionTable Direction_Table;
  // PtypeTable depends on DirectionTable
  const PtypeTable Ptype_Table;
  // DirectionTable, PtypeTable -> Liberty8Table
  const Liberty8Table Liberty8_Table;

  const PtypeEvalTable Ptype_Eval_Table;
  const HashGenTable Hash_Gen_Table;
  // PtypeTable -> PtypeOToEffectPass
  const PtypeOToEffectPass PtypeO_To_Effect_Pass;
  // PtypeTable, DirectionTable -> AddEffectTable
  const AddEffectTable Add_Effect_Table;

  const MoveSignatureTable Move_Signature_Table;
  const PathEncodingTable Path_Encoding_Table;
  const PiecePairEvalTable Piece_Pair_Eval_Table;
  const PtypeProgressTable Ptype_Progress_Table;

  const Centering3x3::Table Centering3x3::table;
  const Neighboring8::Table Neighboring8::table;
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
