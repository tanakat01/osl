/* progress.h
 */
#ifndef _PROGRESS_H
#define _PROGRESS_H

#include "osl/ptype.h"
#include "osl/simpleState.h"
#include "osl/carray.h"
#include <iosfwd>
namespace osl
{
  /** ゲームの進行度を測る駒の種類別の係数 */
  template<Ptype T>
  struct PtypeProgressTraits;
  // 歩
  template<>
  struct PtypeProgressTraits<PAWN>{
    static const int val=2;
  };
  template<>
  struct PtypeProgressTraits<PPAWN>{
    static const int val=2;
  };
  //
  template<>
  struct PtypeProgressTraits<LANCE>{
    static const int val=5;
  };
  template<>
  struct PtypeProgressTraits<PLANCE>{
    static const int val=5;
  };
  //
  template<>
  struct PtypeProgressTraits<KNIGHT>{
    static const int val=5;
  };
  template<>
  struct PtypeProgressTraits<PKNIGHT>{
    static const int val=5;
  };
  //
  template<>
  struct PtypeProgressTraits<SILVER>{
    static const int val=7;
  };
  template<>
  struct PtypeProgressTraits<PSILVER>{
    static const int val=7;
  };
  //
  template<>
  struct PtypeProgressTraits<GOLD>{
    static const int val=8;
  };
  //
  template<>
  struct PtypeProgressTraits<BISHOP>{
    static const int val=7;
  };
  template<>
  struct PtypeProgressTraits<PBISHOP>{
    static const int val=7;
  };
  //
  template<>
  struct PtypeProgressTraits<ROOK>{
    static const int val=10;
  };
  template<>
  struct PtypeProgressTraits<PROOK>{
    static const int val=10;
  };
  //
  template<>
  struct PtypeProgressTraits<KING>{
    static const int val=15;
  };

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

  class SimpleState;
  class Progress
  {
    int val;
  public:
    explicit Progress(SimpleState const& state);
    int getVal() const{ return val; }
    void addVal(int d) { val+=d; }
    static int getProgress(const SimpleState& state)
    {
      const Progress progress(state);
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

    bool operator==(const Progress rhs) const { return val == rhs.val; }
  };
  std::ostream& operator<<(std::ostream& os, Progress prog);
} // namespace osl


#endif /* _PROGRESS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
