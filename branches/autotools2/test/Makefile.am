check_PROGRAMS = testAll testLong testBoard testSearch testNtesuki \
								 testCategory testOpening
LDADD = $(top_builddir)/lib/libosl.la
AM_CXXFLAGS = -I$(top_srcdir)/include \
							-DOSL_HOME=\"@prefix@/share/@PACKAGE@\" \
							-DOSL_DATADIR=\"@prefix@/share/@PACKAGE@/data/\" \
							-DCSAFILES=\"@prefix@/share/@PACKAGE@/data/kifdat/\"  											

testAll_SOURCES      = testAll.cc $(OBJS) 
testLong_SOURCES     = testOne.cc $(OBJS)
testBoard_SOURCES    = testAll.cc $(BOARD_OBJS)
testSearch_SOURCES   = testAll.cc $(SEARCH_OBJS) $(CHECKMATE_OBJS) $(GAME_PLAYING_OBJS)
testNtesuki_SOURCES  = testAll.cc $(NTESUKI_OBJS)
testCategory_SOURCES = testAll.cc $(CATEGORY_OBJS)
testOpening_SOURCES  = testAll.cc $(OPENING_OBJS)

OBJS          = $(BOARD_OBJS) $(SEARCH_OBJS) $(CHECKMATE_OBJS) $(GAME_PLAYING_OBJS) \
								$(CATEGORY_OBJS) $(OPENING_OBJS) $(MISC_OBJS) $(NTESUKI_OBJS) 

# $(filter %.t.cc, $(OBJS)) : %.t : %.t.cc

BOARD_OBJS = board.t.cc ptype.t.cc player.t.cc piece.t.cc move.t.cc direction.t.cc \
	centering3x3.t.cc centering5x3.t.cc neighboring8.t.cc ptypeList.t.cc \
	pathEncoding.t.cc pieceStand.t.cc pieceStandIO.t.cc repetitionCounter.t.cc \
	container/pieceMask.t.cc container/bitXmask.t.cc \
	container/linearMoveMap.t.cc container/moveStack.t.cc \
	container/moveLogProbVector.t.cc \
	misc/fixedCapacityVector.t.cc misc/carray.t.cc misc/carray2d.t.cc \
	misc/mask.t.cc \
	eval/evalState.t.cc eval/pieceEval.t.cc eval/progressEval.t.cc  \
	eval/eachPlayerAttackDefense.t.cc \
	eval/ppair/piecePairIndex.t.cc eval/ppair/piecePairRawEval.t.cc \
	eval/ppair/piecePairPieceEval.t.cc eval/eachPlayerPieceEval.t.cc \
	eval/endgame/attackKing.t.cc eval/endgame/defenseKing.t.cc \
	eval/endgame/attackDefense.t.cc \
	state/simpleState.t.cc \
	state/pawnMaskState.t.cc state/simpleHashState.t.cc \
	state/numEffectState.t.cc effect/moveSignature.t.cc \
	effect/liberty8.t.cc \
	hash/boardKey.t.cc hash/hashKey.t.cc \
	progress/ptypeProgress.t.cc progress/effect5x3.t.cc \
	record/csa.t.cc \
	record/kanjiPrint.t.cc \
	record/kisen.t.cc \
	record/psn.t.cc \
	record/record.t.cc \
	move_generator/addEffect.t.cc \
	move_generator/addEffect8.t.cc \
	move_generator/addEffect8Defense.t.cc \
	move_generator/allMoves.t.cc \
	move_generator/attackToPinned.t.cc \
	move_generator/capture.t.cc \
	move_generator/captureEffectToAroundKing8.t.cc \
	move_generator/dropAroundKing8.t.cc \
	move_generator/escapeMoves.t.cc \
	move_generator/kingWalk.t.cc \
	move_generator/openKingRoad.t.cc \
	move_generator/promote.t.cc \
	move_generator/safeDropMajorPiece.t.cc \
	move_classifier/attackDefenceAroundKing.t.cc \
	move_classifier/blockLongEffect.t.cc \
	move_classifier/check.t.cc \
	move_classifier/kingOpenMove.t.cc \
	move_classifier/pawnDropCheckmate.t.cc \
	move_classifier/safeMove.t.cc \
	move_classifier/trapRook.t.cc \
	move_order/captureEstimation.t.cc \
	move_order/captureSort.t.cc \
	move_order/cheapPtype.t.cc \
	move_order/promotion.t.cc \
	move_action/safeFilter.t.cc \
	effect_util/additionalEffect.t.cc \
	effect_util/effectUtil.t.cc \
	effect_util/pin.t.cc \
	effect_util/sendOffPosition.t.cc \
	effect_util/shadowEffect.t.cc \
	effect_util/unblockableCheck.t.cc \
	threatmate/kfendPredictor.t.cc \
	threatmate/richPredictor.t.cc \
	enter_king/enterKing.t.cc 
RECORD_OBJS = csa.t.cc record.t.cc kisen.t.cc psn.t.cc kanjiPrint.t.cc 
MOVE_GENERATOR_OBJS = allMoves.t.cc addEffect.t.cc capture.t.cc \
  escapeMoves.t.cc promote.t.cc kingWalk.t.cc dropAroundKing8.t.cc \
  openKingRoad.t.cc captureEffectToAroundKing8.t.cc safeDropMajorPiece.t.cc \
	addEffect8.t.cc attackToPinned.t.cc addEffect8Defense.t.cc
MOVE_CLASSIFIER_OBJS = check.t.cc kingOpenMove.t.cc safeMove.t.cc \
	pawnDropCheckmate.t.cc attackDefenceAroundKing.t.cc \
	blockLongEffect.t.cc trapRook.t.cc 
MOVE_ORDER_OBJS = promotion.t.cc cheapPtype.t.cc captureSort.t.cc \
	captureEstimation.t.cc
EFFECT_UTIL_OBJS = pin.t.cc additionalEffect.t.cc unblockableCheck.t.cc \
	effectUtil.t.cc sendOffPosition.t.cc
THREATMATE_OBJS = kfendPredictor.t.cc richPredictor.t.cc
SEARCH_OBJS = search/mtdf.t.cc search/problems.cc search/simpleHashRecord.t.cc search/fixedEval.t.cc \
	search/searchRecorder.t.cc search/simpleHashTable.t.cc search/searchMoveSorter.t.cc \
	search/mtdfSimpleHashTable.t.cc search/mtdfIterativeDeepening.t.cc \
	search/mtdfRpID.t.cc search/mtdfdebug.cc search/progressMtdfRpID.t.cc \
	search/threatmateState.t.cc search/dualThreatmateState.t.cc search/lRUMoves.t.cc \
	search/quiescenceSearch.t.cc search/quiescenceRecord.t.cc search/quiescenceGenerator.t.cc \
	search/dominanceCheck.t.cc search/bigramKillerMove.t.cc search/sacrificeCheck.t.cc \
	search/shouldPromoteCut.t.cc search/searchMoveVector.t.cc search/historyTable.t.cc \
	search/analyzer/dotAnalyzer.t.cc search/analyzer/dotAnalyzerProof.t.cc \
	search/analyzer/tableAnalyzer.t.cc 
CHECKMATE_OBJS = checkmate/dualCheckmateSearcher.t.cc checkmate/proofDisproof.t.cc \
	checkmate/checkHashRecord.t.cc checkmate/oracleProver.t.cc checkmate/oracleDisprover.t.cc \
	checkmate/oracleProverLight.t.cc checkmate/oracleProverLastMove.t.cc checkmate/proofPieces.t.cc \
	checkmate/arrayCheckHashTable.t.cc checkmate/checkMoveGenerator.t.cc \
	checkmate/dominanceTable.t.cc checkmate/sameBoardList.t.cc checkmate/pawnCheckmateMoves.t.cc \
	checkmate/checkmateSearcher.t.cc checkmate/checkmateSearcherArrayTable.t.cc \
	checkmate/checkmateSearcherPlain.t.cc checkmate/checkmateSearcherDominanceTable.t.cc \
	checkmate/fixedDepthSearcher.t.cc checkmate/checkmateIfCapture.t.cc \
	checkmate/immediateCheckmate.t.cc checkmate/proofNumberTable.t.cc \
	checkmate/analyzer/proofTreeDepth.t.cc 
NTESUKI_OBJS = ntesuki/pdNtesukiResult.t.cc ntesuki/pdNtesukiRecord.t.cc ntesuki/pdNtesukiTable.t.cc \
	ntesuki/ntesukiCheckmateReason.t.cc \
	ntesuki/ntesukiMoveGenerator.t.cc ntesuki/ntesukiSearcher.t.cc ntesuki/ntesukiSimulationSearcher.t.cc
GAME_PLAYING_OBJS = game_playing/recordTracer.t.cc game_playing/bookPlayer.t.cc game_playing/csaClient.t.cc \
	game_playing/gnuShogiClient.t.cc game_playing/historyToTable.t.cc game_playing/searchPlayer.t.cc \
	game_playing/gameState.t.cc game_playing/mtdfPlayer.t.cc game_playing/alphaBetaPlayer.t.cc
CATEGORY_OBJS = category/kingEscape.t.cc category/check.t.cc category/fWMoveGen.t.cc \
	category/standardMoveGenerator.t.cc category/defense.t.cc category/capture.t.cc \
	category/bigram.t.cc category/pawn.t.cc category/gold.t.cc category/majorPiece.t.cc category/knight.t.cc \
	category/breakThreatmate.t.cc
OPENING_OBJS = record/opening/openingBook.t.cc
MISC_OBJS = misc/alarm.t.cc


