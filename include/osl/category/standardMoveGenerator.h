/* standardMoveGenerator.h
 */
#ifndef _STANDARD_MOVE_GENERATOR_H
#define _STANDARD_MOVE_GENERATOR_H

#include "osl/category/categoryList.h"
#include "osl/category/takeBack.h"
#include "osl/category/check.h"
#include "osl/category/kingEscape.h"
#include "osl/category/capture.h"
#include "osl/category/addEffect.h"
#include "osl/category/promote.h"
#include "osl/category/escape.h"
#include "osl/category/ptypePosition.h"
#include "osl/category/pawn.h"
#include "osl/category/silver.h"
#include "osl/category/mate.h"
#include "osl/category/classify.h"

#define CL CategoryList
namespace osl
{
  namespace category
  {
    /**
     * 確率探索で使う MoveGenerator
     * 確率を測った時と同じ順番を保つ必要があることに注意
     */
    typedef 
    CL<TakeBack, 
       CL<KingEscape, 
	  CL<ImmediateEscape,
	     CL<ImmediateAntiPawnPromotion,
		CL<ContinueCapture,
		   CL<JoiningPawns,
		      CL<DropAfterOpposingPawn,
			 CL<SilverHeadOfLastKnight,
			    CL<Check, 
			       CL<Escape,
				  CL<Classify<	// ここで GenerateAllMoves
      CL<Capture,
	 CL<AddEffectToLastEffect,
	    CL<StabInTheBack,
	       CL<Promote,
		  CL<AddEffect,
		     CL<AddSupport,
			CL<DirectAttackToKing8,
			   CL<DirectDefenseToKing8,
			      CL<SilverHeadOfKnight,
				 CL<SlowApproach,
				    CL<EnteringKing,
				       CL<PtypePosition> > > > > > > > > > > >
    > > > > > > > > > > > >
    StandardMoveGenerator;

    /**
     * 2003年の選手権後にしばらく使っていた MoveGenerator
     */
    typedef 
    CL<TakeBack, 
       CL<KingEscape, 
	  CL<Check, 
	     CL<Classify<	// ここで GenerateAllMoves
      CL<Capture,
	 CL<Escape,
	    CL<Promote,
	       CL<AddEffect,
		  CL<PtypePosition> > > > > > 
    > > > >
    OldMoveGenerator;
  } // namespace category

  using category::StandardMoveGenerator;

} // namespace osl
#undef CL

#endif /* _STANDARD_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
