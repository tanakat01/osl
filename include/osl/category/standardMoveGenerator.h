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
#include "osl/category/defense.h"
#include "osl/category/ptypePosition.h"
#include "osl/category/pawn.h"
#include "osl/category/silver.h"
#include "osl/category/mate.h"
#include "osl/category/bigramPosition.h"
#include "osl/category/classify.h"
#include "osl/category/pass.h"
#include "osl/category/gold.h"
#include "osl/category/majorPiece.h"
#include "osl/category/knight.h"
#include "osl/category/breakThreatmate.h"

#define CL(x,y) CategoryList<x,y >
namespace osl
{
  namespace category
  {
    /**
     * NewMoveGenerator で使うカテゴリの一部 
     */
    typedef 
    Classify<
      CL(Escape<GOLD>,
	 CL(Escape<SILVER>,
	    CL(Capture<PAWN>,
	       CL(StabInTheBack,
		  CL(Promote,
		     CL(SideAttack,
			CL(SideAttackDrop,
			   CL(AddEffect,
			      CL(AddSupport,
				 CL(DirectAttackToKing8,
				    CL(DirectDefenseToKing8,
				       CL(SilverHeadOfKnight,
					  CL(SlowApproach,
					     CL(Escape<KNIGHT>,
						CL(Escape<LANCE>,
						   CL(Escape<PAWN>,
						      CL(AntiPromotion,
							 CL(EnteringKing,
							    CL(PtypePosition,
							       NullCategory
							      )))))))))))))))))))>    
    NewClassifier_t;
    struct NewClassifier : public NewClassifier_t
    {
    };
    typedef Classify<CL(EnoughEffectCheck,
			NullCategory)>
    MiscClassifier;
    /**
     * 確率探索で使う MoveGenerator.
     */
    typedef 
    CL(KingEscape, 
       CL(BigramPosition,
	  CL(SamePlayerBigramPosition,
	     CL(BigramHistory,
		CL(PawnBeforePawn,
		   CL(MiscClassifier,
		      CL(Capture<ROOK>,
			 CL(Capture<BISHOP>,
			    CL(Pass,
			       CL(Check,
				  CL(Escape<ROOK>,
				     CL(Escape<BISHOP>,
					CL(Capture<GOLD>,
					   CL(Capture<SILVER>,
					      CL(Capture<KNIGHT>,
						 CL(Capture<LANCE>,
						    CL(NewClassifier,
						       NullCategory
						      )))))))))))))))))
      NewMoveGenerator_t;
    struct NewMoveGenerator : public NewMoveGenerator_t
    {
    };
    /**
     * LegacyMoveGenerator で使うカテゴリの一部.
     * 確率がそれほど高くない手をまとめて作ってから分類するカテゴリ
     */
    typedef 
    Classify<
      CL(OpenAttack,
	 CL(Escape<GOLD>,
	    CL(Escape<SILVER>,
	       CL(Capture<PAWN>,
		  CL(AddEffectToLastEffect,
		     CL(StabInTheBack,
			CL(Promote,
			   CL(KnightDoubleAttack,
			      CL(SideAttack,
				 CL(SideAttackDrop,
				    CL(AddEffect,
				       CL(AddSupport,
					  CL(RookAddPawnSupport,
					     CL(KnightToAttack,
						CL(JoiningKnights,
						   CL(RookAddLanceSupport,
						      CL(DirectAttackToKing8,
							 CL(PrepareRookPromotion,
							    CL(DirectDefenseToKing8,
							       CL(SilverHeadOfKnight,
								  CL(SlowApproach,
								     CL(LureGoldDiagonally,
									CL(PrepareForkGold,
									   CL(TrapRook,
									      CL(DanglingPawn,
										 CL(GambitPawn,
										    CL(MoveSaGWithPawn,
										       CL(Escape<KNIGHT>,
											  CL(Escape<LANCE>,
											     CL(PawnStopBishopEffect,
												CL(PawnOnLance,
												   CL(Escape<PAWN>,
												      CL(AntiPromotion,
													 CL(AnchorPawn,
													    CL(ForwardPawnWithRookSupport,
													       CL(DropPieceOnEscapeRoute,
														  CL(EnteringKing,
														     CL(PtypePosition,
															NullCategory
														       ))))))))))))))))))))))))))))))))))))))>
    LegacyClassifier_t;
    struct LegacyClassifier : public LegacyClassifier_t
    {
    };
    /**
     * 確率探索で使う MoveGenerator
     *
     * 確率を測った時と同じ順番を保つ必要があることに注意
     */
    typedef 
    CL(KingEscape, 
     CL(BreakThreatmate,
       CL(TakeBack, 
	  CL(Capture<ROOK>,
	     CL(ContinueCapture,
		CL(Capture<BISHOP>,
		   CL(ImmediateEscape,
		      CL(ImmediateAntiPawnPromotion,
			 CL(Pass,
			    CL(BigramAttack,
			       CL(JoiningPawns,
				  CL(DropAfterOpposingPawn,
				     CL(SilverHeadOfLastKnight,
					CL(Check,
					   CL(Escape<ROOK>,
					      CL(Escape<BISHOP>,
						 CL(Capture<GOLD>,
						    CL(Capture<SILVER>,
						       CL(Capture<KNIGHT>,
							  CL(Capture<LANCE>,
							     CL(AddEffectToLastMove,
								CL(SafeDropMajorPiece,
								   CL(LegacyClassifier,
								      NullCategory
								     )))))))))))))))))))))))
      LegacyMoveGenerator_t;
    struct LegacyMoveGenerator : public LegacyMoveGenerator_t
    {
    };
#ifdef USE_NEW_GENERATOR
    typedef NewMoveGenerator StandardMoveGenerator;
#else
    typedef LegacyMoveGenerator StandardMoveGenerator;
#endif
  } // namespace category

  using category::StandardMoveGenerator;

} // namespace osl
#undef CL

#endif /* _STANDARD_MOVE_GENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
