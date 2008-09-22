OSL_HOME = ..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

# type (cd osl/release; make) to build optimized library
ifdef RELEASE
else
DEBUG=t
endif

ifdef DEBUG
CXXOPTFLAGS ?= -O -DDEBUG
else
CXXOPTFLAGS = $(RELEASE_CXX_OPTFLAGS) -DNDEBUG
endif

WARNING_FLAGS += -Werror
ifneq ($(CXX),icc)
## gcc
ifdef RELEASE
WARNING_FLAGS += $(WARN_INLINE)
ifndef PROFILE
CXXOPTFLAGS += -fomit-frame-pointer
endif
else
OTHERFLAGS = $(DEBUGFLAGS)
endif
OTHERFLAGS += -pipe $(CPUOPTION)
endif

CXXFLAGS = -DOSL_HOME=\"$(shell dirname `pwd`)\" $(CXXOPTFLAGS) $(OTHERFLAGS) \
	$(WARNING_FLAGS) $(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : update-headers
	$(MAKE) $(LIBOSL_BOARD)
	$(MAKE) $(LIBOSL_SEARCH)
	$(MAKE) $(LIBOSL_STD)

OBJS = 	$(LIB_BOARD_OBJS) $(LIB_SEARCH_OBJS)
LIB_BOARD_OBJS = \
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	$(patsubst %.o,move_classifier/%.o,$(MOVE_CLASSIFIER_OBJS)) \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,stat/%.o,$(STAT_OBJS)) \
	$(patsubst %.o,effect_util/%.o,$(EFFECT_UTIL_OBJS)) \
	$(patsubst %.o,threatmate/%.o,$(THREATMATE_OBJS))  \
	$(EXCEPTIONAL_SEARCH_OBJS) \
	$(BASIC_OBJS)
LIB_SEARCH_OBJS = \
	$(patsubst %.o,category/%.o,$(CATEGORY_OBJS)) \
	$(patsubst %.o,rating/%.o,$(RATING_OBJS)) \
	$(patsubst %.o,search/%.o,$(SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(CHECKMATE_OBJS)) \
	$(patsubst %.o,game_playing/%.o,$(GAME_PLAYING_OBJS)) \
	$(patsubst %.o,brinkmate/%.o,$(BRINKMATE_OBJS)) \
	c/facade.o
LIB_STD_OBJS = \
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	$(patsubst %.o,move_classifier/%.o,$(STD_MOVE_CLASSIFIER_OBJS)) \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,stat/%.o,$(STD_STAT_OBJS)) \
	$(patsubst %.o,effect_util/%.o,$(EFFECT_UTIL_OBJS)) \
	$(patsubst %.o,threatmate/%.o,$(THREATMATE_OBJS))  \
	$(EXCEPTIONAL_SEARCH_OBJS) \
	$(STD_BASIC_OBJS) \
	$(patsubst %.o,category/%.o,$(STD_CATEGORY_OBJS)) \
	$(patsubst %.o,rating/%.o,$(STD_RATING_OBJS)) \
	$(patsubst %.o,search/%.o,$(STD_SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(STD_CHECKMATE_OBJS)) \
	$(patsubst %.o,game_playing/%.o,$(STD_GAME_PLAYING_OBJS)) 

ifdef USE_NTESUKI
 LIB_SEARCH_OBJS += $(patsubst %.o,ntesuki/%.o,$(NTESUKI_OBJS)) 
endif

STD_BASIC_OBJS = stl/pool_allocator.o \
	hash/boardKey.o hash/hashKey.o hash/hashKeyStack.o \
	effect/numBitmapEffect.o effect/boardBitMask.o \
	effect/liberty8.o effect/liberty8Table.o effect/moveSignature.o \
	apply_move/doUndoMoveLock.o mobility/allMobility.o \
	container/bitXmask.o container/pieceMask.o container/moveStack.o \
	container/moveVector.o container/moveLogProbVector.o \
	container/pieceVector.o container/ptypeOPositionVector.o \
	container/nearMask.o container/pieceValues.o container/position8.o \
	container/boardMask.o \
	eval/pieceEval.o eval/progressEval.o eval/see.o \
	eval/endgame/attackKing.o eval/endgame/defenseKing.o \
	eval/endgame/kingPieceTable.o eval/endgame/attackDefense.o \
	eval/ppair/piecePairRawTable.o eval/ppair/piecePairPieceTable.o \
	eval/ppair/piecePairEvalBase.o \
	eval/experimental/weights.o \
	eval/experimental/ptypeAttackedLong.o eval/experimental/fromEffect.o \
	eval/experimental/ptypePosition.o eval/experimental/kingArea.o \
	eval/experimental/midgameEval.o eval/experimental/piecePair.o \
	eval/experimental/testEval.o eval/experimental/pieceEval.o \
	eval/experimental/pin.o eval/experimental/pieceStand.o \
	eval/experimental/mobility.o eval/experimental/kingTable.o \
	eval/experimental/king8.o eval/experimental/minorPiece.o \
	eval/experimental/majorPiece.o \
	state/pawnMaskState.o \
	state/numEffectState.o state/hashEffectState.o state/simpleState.o \
	progress/ptypeProgress.o progress/effect5x3.o \
	progress/effect5x3d.o progress/effect5x3Table.o \
	progress/experimental/testProgress.o \
	ptypeList.o ptype.o position.o player.o piece.o \
	offset.o offset32.o pieceTable.o boardTable.o ptypeTable.o \
	move.o direction.o  positionCompressor.o sennichite.o \
	centering3x3.o centering5x3.o \
	moveLogProb.o pieceStand.o pieceStandIO.o pathEncoding.o \
	tables.o repetitionCounter.o oslConfig.o \
	misc/mask.o misc/trace.o misc/realTime.o misc/random.o misc/perfmon.o \
	misc/alarm.o misc/nonBlockDelete.o \
	misc/ncores.o misc/base64.o misc/ctime.o \
	enter_king/enterKing.o
BASIC_OBJS = $(STD_BASIC_OBJS) \
	effect/signatureEffect.o \
	misc/log/htmlPerformanceLog.o misc/log/textPerformanceLog.o \
	misc/sjis2euc.o 
# LIB_SEARCH_OBJS の方が相応しいがtables.ccの関係で LIB_BOARD_OBJS に
# 入れる必要があるもの
EXCEPTIONAL_SEARCH_OBJS = \
	checkmate/immediateCheckmateTable.o checkmate/proofNumberTable.o  \
	checkmate/king8Info.o 

MOVE_GENERATOR_OBJS = open.o addEffect_.o drop.o allMoves.o escape_.o \
	pieceOnBoard.o capture_.o promote_.o addEffectTable.o legalMoves.o \
	addEffect8.o addEffect8Table.o attackToPinned.o additionalLance.o
STD_MOVE_CLASSIFIER_OBJS = check_.o safeMove.o kingOpenMove.o \
	blockLongEffect.o trapRook.o
MOVE_CLASSIFIER_OBJS = $(STD_MOVE_CLASSIFIER_OBJS) canAttackInNMoves.o 
RECORD_OBJS = record.o csa.o csaString.o kisen.o opening/openingBook.o psn.o \
	csaRecord.o compactBoard.o miniBoard.o kanjiPrint.o usi.o kanjiMove.o \
	ki2.o 
STD_SEARCH_OBJS = killerMoveTable.o bigramKillerMove.o quiescenceSearch2.o \
	searchRecorder.o searchMoveSet.o sortCaptureMoves.o \
	simpleHashTable.o categoryFlags.o quiescenceGenerator.o timeControl.o \
	threatmateState.o dualThreatmateState.o \
	searchState2.o historyTable.o hasTimer.o \
	simpleHashRecord.o quiescenceRecord.o searchMoveVector.o \
	alphaBeta2.o alphaBeta2Parallel.o checkmateSearcherHolder.o \
	moveGenerator.o \
	analyzer/recordSet_.o 
SEARCH_OBJS = $(STD_SEARCH_OBJS) \
	searchWindow.o quiescenceSearch.o quiescenceLog.o \
	recordStack.o searchState.o mtdf.o nullWindowSearch.o \
	analyzer/dotAnalyzer.o analyzer/tableAnalyzer.o \
	analyzer/dotAnalyzerAll.o analyzer/dotAnalyzerProof.o \
	analyzer/dotWriter.o analyzer/logWriter.o \
	parallelSearch.o searchMoveSorter.o 
STD_CHECKMATE_OBJS = dualCheckmateSearcher.o twinList.o pieceCost.o twinTable.o \
	proofPieces.o disproofPieces.o fixedDepthSearcher.o \
	checkmateSearcher.o checkmateRecorder.o checkMove.o oracleDisprover.o \
	checkHashRecord.o checkMoveGenerator.o visitedCounter.o \
	oraclePool.o oraclePoolLastMove.o oracleProver.o oracleProverLight.o \
	proofDisproof.o dominanceTable.o checkMoveList.o \
	limitToCheckCount.o checkStack.o sameBoardList.o \
	checkmateIfCapture.o immediateCheckmate.o checkMoveListProvider.o 
CHECKMATE_OBJS = $(STD_CHECKMATE_OBJS) \
	simpleCheckHashTable.o arrayCheckHashTable.o \
	analyzer/checkTableAnalyzer.o analyzer/showAllTree.o \
	analyzer/treeWriter.o analyzer/recordSet.o analyzer/treeTraverser.o \
	analyzer/proofTreeTraverser.o analyzer/disproofTreeTraverser.o \
	analyzer/proofTreeDepth.o 
NTESUKI_OBJS = ntesukiRecord.o ntesukiTable.o ntesukiMove.o ntesukiMoveList.o ntesukiMoveGenerator.o \
	ntesukiSearcher.o ntesukiSimulationSearcher.o oracleProverLight.o \
	ntesukiMoveGenerator.o
STD_CATEGORY_OBJS = breakThreatmate.o \
	analyzer/categoryMoveVector.o 
CATEGORY_OBJS = $(STD_CATEGORY_OBJS) bigramPosition.o \
	standardMoveGenerator.o fWMoveGen.o takeBack.o check.o \
	capture.o escape.o promote.o addEffect.o ptypePosition.o \
	mate.o defense.o probTable.o kingEscape.o gold.o\
	pawn.o silver.o fullWidth.o ptypePtypeProbTable.o categoryUtil.o \
	majorPiece.o moveEvaluation.o \
	knight.o lance.o \
	analyzer/probOfEachCategory.o analyzer/generateCategoryMoves.o
STD_RATING_OBJS = feature.o group.o featureSet.o \
	ratedMove.o ratedMoveVector.o ratingEnv.o \
	feature/pattern.o feature/capture.o feature/checkmate.o feature/position.o \
	feature/countEffect2.o feature/bigramAttack.o feature/king8.o \
	group/bigramGroup.o group/captureGroup.o group/positionGroup.o \
	group/patternGroup.o group/escape.o group/king8Group.o
RATING_OBJS = $(STD_RATING_OBJS) bradleyTerry.o 
STD_STAT_OBJS = twoDimensionalStatistics.o histogram.o ratio.o activityCount.o
STAT_OBJS = $(STD_STAT_OBJS) \
	diagonalPreconditioner.o  iterativeLinearSolver.o \
	preconditioner.o matrixMultiplier.o sparseRegressionMultiplier.o \
	instanceMultiplier.o sparseInstance.o
EFFECT_UTIL_OBJS = additionalEffect.o effectUtil.o shadowEffect.o \
	neighboring8Direct.o neighboring25Direct.o sendOffPosition.o \
	neighboring8Effect.o pin.o virtualPin.o
STD_GAME_PLAYING_OBJS = gameState.o computerPlayer.o csaLogger.o \
	gameManager.o gnuShogiClient.o csaClient.o cuiClient.o \
	openingBookTracer.o winCountTracer.o recordTracer.o \
	alphaBetaPlayer.o bookPlayer.o timeKeeper.o \
	csaTime.o weightTracer.o historyToTable.o searchPlayer.o \
	tableStack.o speculativeSearchPlayer.o speculativeModel.o \
	speculativeAllMoves.o moveWithComment.o
GAME_PLAYING_OBJS = $(STD_GAME_PLAYING_OBJS) \
	mtdfPlayer.o threadForEachMove.o 
BRINKMATE_OBJS = searcher.o brinkmateTable.o brinkmateState.o \
	threatmatePool.o
THREATMATE_OBJS = kfendPredictor.o richPredictor.o

SRCS = $(patsubst %.o,%.cc,$(OBJS))
DEPS = $(patsubst %.cc,.deps/%.cc.d,$(SRCS))

ifeq ($(USE_GCH),yes)
HEADER_DEPS = $(patsubst %,.deps/%.d,$(HEADERS))
endif

-include $(DEPS) $(HEADER_DEPS)

libosl_board.a : $(LIB_BOARD_OBJS)
libosl_search.a : $(LIB_SEARCH_OBJS)
libosl_std.a : $(LIB_STD_OBJS)
libosl_%.a:
	-mkdir .objs
	(cd .objs; for o in $^; do \
	  target=`echo $$o|sed -e 's/\//-/g'`; \
	  if [ ! -f $$target ]; then \
	    ln -s ../$$o $$target; \
	  fi; \
	done)
	$(ARC) $@ $(patsubst %,.objs/%,$(subst /,-,$^))
	-$(RANLIB) $@

### 今まであったファイルが消えた時に必要 (ファイル名の変更など)
light-clean:
	-rm -rf .deps .objs .gch 
	-rm -f *.a
### バイナリ互換性がなくなった時に必要 (gcc のバージョンアップなど)
clean: light-clean
	-rm $(OBJS)
distclean: clean 
	rm -f *~

ifeq ($(USE_GCH),yes)
update-headers: $(patsubst %,.gch/%.gch,$(HEADERS))
else
update-headers: 
endif
