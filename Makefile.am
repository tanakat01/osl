ACLOCAL_AMFLAGS = -I config
SUBDIRS = . lib sample doc tools

EXTRA_DIST = data

nobase_pkgdata_DATA = data/bigram/attack.txt \
                      data/bigram/defense.txt \
                      data/bigram/prev-prev.txt \
                      data/bigram/prev.txt   \
                      data/category/AddEffect!.txt \
                      data/category/AddEffect.txt \
                      data/category/AddEffectToLastEffect.txt \
                      data/category/AddSupport.txt \
                      data/category/AnchorPawn.txt \
                      data/category/AntiPawnPromotion!.txt \
                      data/category/AntiPromotion.txt \
                      data/category/Capture-BISHOP.txt \
                      data/category/Capture-GOLD.txt \
                      data/category/Capture-KNIGHT.txt \
                      data/category/Capture-LANCE.txt \
                      data/category/Capture-PAWN.txt \
                      data/category/Capture-ROOK.txt \
                      data/category/Capture-SILVER.txt \
                      data/category/Check.txt \
                      data/category/ContinueCapture.txt \
                      data/category/DanglingPawn.txt \
                      data/category/DirectAttackToKing8.txt \
                      data/category/DirectDefenseToKing8.txt \
                      data/category/DropAfterOpposingPawn.txt \
                      data/category/EnoughEffectCheck.txt \
                      data/category/EnteringKing.txt \
                      data/category/Escape!.txt \
                      data/category/Escape-BISHOP.txt \
                      data/category/Escape-GOLD.txt \
                      data/category/Escape-KNIGHT.txt \
                      data/category/Escape-LANCE.txt \
                      data/category/Escape-PAWN.txt \
                      data/category/Escape-ROOK.txt \
                      data/category/Escape-SILVER.txt \
                      data/category/ForwardPawnWithRookSupport.txt \
                      data/category/GambitPawn.txt \
                      data/category/JoiningKnights.txt \
                      data/category/JoiningPawns.txt \
                      data/category/KingEscape.txt \
                      data/category/KnightDoubleAttack.txt \
                      data/category/KnightToAttack.txt \
                      data/category/LureGoldDiagonally.txt \
                      data/category/MoveSaGWithPawn.txt \
                      data/category/OpenAttack.txt \
                      data/category/PawnBeforePawn.txt \
                      data/category/PawnOnLance.txt \
                      data/category/PawnStopBishopEffect.txt \
                      data/category/PrepareForkGold.txt \
                      data/category/PrepareRookPromotion.txt \
                      data/category/Promote.txt \
                      data/category/PtypePosition.txt \
                      data/category/RookAddLanceSupport.txt \
                      data/category/RookAddPawnSupport.txt \
                      data/category/SafeDropMajorPiece.txt \
                      data/category/SideAttack.txt \
                      data/category/SideAttackDrop.txt \
                      data/category/SilverHeadOfKnight!.txt \
                      data/category/SilverHeadOfKnight.txt \
                      data/category/SlowApproach.txt \
                      data/category/StabInTheBack.txt \
                      data/category/TakeBack.txt \
                      data/category/TrapRook.txt 


.PHONY: doxygen reallyclean

libtool: $(LIBTOOL_DEPS)
	$(SHELL) ./config.status --recheck
	
hoge :
	cd test; $(MAKE) $(AM_MAKEFLAGS) -f Makefile.orig 

# An original rule. This is not automatically revoked.
doxygen :
	$(MAKE) -C doc doxygen

# An origianl rule. Clean all the files that are generated.
reallyclean : clean
	$(MAKE) -C doc reallyclean
