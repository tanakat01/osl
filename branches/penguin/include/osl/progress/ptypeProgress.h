/* ptpeProgress.h
 */
#ifndef PROGRESS_PTYPE_PROGRESS_H
#define PROGRESS_PTYPE_PROGRESS_H

#include "osl/ptype.h"
#include "osl/state/simpleState.h"
#include "osl/misc/carray.h"
#include <iosfwd>
namespace osl
{
  namespace progress
  {
    /** ゲームの進行度を駒が自陣からどの程度前に進んでいるかの和で表現
     */
    class PtypeProgressTable
    {
    private:
      CArray<int,PTYPE_SIZE> ptype2Val;
      CArray2d<int,PTYPEO_SIZE,Position::SIZE> pos2Val;
      static const CArray<int,10> yVals;
    public:
      PtypeProgressTable();
      ~PtypeProgressTable();
      int getVal(PtypeO ptypeo,Position pos) const{
	return pos2Val[ptypeo-PTYPEO_MIN][pos.index()];
      }
    };
    extern const PtypeProgressTable Ptype_Progress_Table;

    class PtypeProgress
    {
      int val;
    public:
      explicit PtypeProgress(SimpleState const& state);
      int getVal() const{ return val; }
      void addVal(int d) { val+=d; }
      static int getProgress(const SimpleState& state)
      {
	const PtypeProgress progress(state);
	return progress.getVal();
      }
      void doSimpleMove(const SimpleState& state,Position from, Position to, 
			int promoteMask)
      {
	const Piece moving = state.getPieceOnBoard(from);
	const PtypeO ptypeo = moving.ptypeO(); // 現在 promote は値に影響しない
	val += Ptype_Progress_Table.getVal(ptypeo,to)
	  - Ptype_Progress_Table.getVal(ptypeo,from);
      }
      void doDropMove(const SimpleState& state,Position to,Ptype ptype)
      {
	PtypeO ptypeo = newPtypeO(state.getTurn(), ptype);
	val += Ptype_Progress_Table.getVal(ptypeo,to)
	  - Ptype_Progress_Table.getVal(ptypeo,Position::STAND());
      }
      void doCaptureMove(const SimpleState& state,Position from, Position to, 
			 Piece target,int promoteMask)
      {
	const Piece moving = state.getPieceOnBoard(from);
	const PtypeO ptypeo = moving.ptypeO(); // 現在 promote は値に影響しない
	const PtypeO capturePtypeO = target.ptypeO();

	val += Ptype_Progress_Table.getVal(capturePtypeO, Position::STAND())
	  - Ptype_Progress_Table.getVal(capturePtypeO, to)
	  + Ptype_Progress_Table.getVal(ptypeo, to)
	  - Ptype_Progress_Table.getVal(ptypeo, from);
      }

      bool operator==(const PtypeProgress rhs) const { return val == rhs.val; }
    };
    std::ostream& operator<<(std::ostream& os, PtypeProgress prog);
  } // namespace progress
} // namespace osl


#endif /* PROGRESS_PTYPE_PROGRESS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
