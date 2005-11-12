OSL_HOME = ..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

# type (cd osl/release; make) to build optimized library
ifdef RELEASE
else
DEBUG=t
endif

ifdef PROFILE
PROF = -g -pg
endif

ifeq ($(CXX),icc)
ifdef DEBUG
CXXOPTFLAGS ?= -O
OTHERFLAGS = -w1 -DDEBUG
else
CXXOPTFLAGS ?= -O3 -ipo_c -ipo_obj -unroll8
OTHERFLAGS =  -w1 -DNDEBUG
endif
else
## gcc
WARNING_FLAGS += -Wall -Wwrite-strings -Werror
#WARNING_FLAGS += -Wall -W -Werror
# -W はまだ大量の警告が出る
OTHERFLAGS = -pipe $(WARNING_FLAGS) $(DEBUGFLAGS) $(CPUOPTION)
ifdef DEBUG
CXXOPTFLAGS ?= -O0 -DDEBUG 
else
CXXOPTFLAGS = -Winline $(RELEASE_CXX_OPTFLAGS) -DNDEBUG
ifndef PROF
CXXOPTFLAGS += -fomit-frame-pointer
endif
OTHERFLAGS +=  -Winline
endif
endif

CXXFLAGS = -DOSL_HOME=\"$(shell dirname `pwd`)\" $(CXXOPTFLAGS) $(OTHERFLAGS) \
	$(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : update-headers
	$(MAKE) libosl.a

OBJS = 	\
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	$(patsubst %.o,move_classifier/%.o,$(MOVE_CLASSIFIER_OBJS)) \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,search/%.o,$(SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(CHECKMATE_OBJS)) \
	$(patsubst %.o,ntesuki/%.o,$(NTESUKI_OBJS)) \
	$(patsubst %.o,category/%.o,$(CATEGORY_OBJS)) \
	$(patsubst %.o,stat/%.o,$(STAT_OBJS)) \
	$(patsubst %.o,effect_util/%.o,$(EFFECT_UTIL_OBJS)) \
	$(patsubst %.o,game_playing/%.o,$(GAME_PLAYING_OBJS)) \
	$(patsubst %.o,brinkmate/%.o,$(BRINKMATE_OBJS)) \
	$(patsubst %.o,threatmate/%.o,$(THREATMATE_OBJS)) \
	stl/pool_allocator.o \
	hash/boardKey.o hash/hashKey.o hash/hashKeyStack.o \
	effect/numBitmapEffect.o \
	effect/moveSignature.o effect/boardBitMask.o \
	effect/signatureEffect.o effect/liberty8.o effect/liberty8Table.o \
	apply_move/doUndoMoveLock.o \
	container/bitXmask.o container/pieceMask.o container/moveStack.o \
	container/moveVector.o container/moveLogProbVector.o \
	container/pieceVector.o container/ptypeOPositionVector.o \
	container/nearMask.o container/pieceValues.o container/position8.o \
	eval/pieceEval.o eval/progressEval.o \
	eval/eachPlayerPieceEval.o eval/eachPlayerAttackDefense.o \
	eval/eachPlayerProgressEval.o \
	eval/endgame/attackKing.o eval/endgame/defenseKing.o \
	eval/endgame/kingPieceTable.o eval/endgame/attackDefense.o \
	eval/ppair/piecePairRawTable.o eval/ppair/piecePairPieceTable.o \
	eval/ppair/piecePairEvalBase.o \
	state/pawnMaskState.o state/evalHashEffectState.o \
	state/numEffectState.o state/hashEffectState.o state/simpleState.o \
	progress/ptypeProgress.o progress/effect5x3.o \
	progress/effect5x3Table.o \
	ptypeList.o ptype.o position.o player.o piece.o \
	offset.o offset32.o pieceTable.o boardTable.o ptypeTable.o \
	move.o direction.o  positionCompressor.o sennichite.o \
	centering3x3.o centering5x3.o \
	moveLogProb.o pieceStand.o pieceStandIO.o pathEncoding.o \
	tables.o repetitionCounter.o oslConfig.o \
	misc/mask.o misc/trace.o misc/realTime.o misc/random.o misc/perfmon.o \
	misc/alarm.o

MOVE_GENERATOR_OBJS = open.o addEffect.o drop.o allMoves.o escape.o \
	pieceOnBoard.o capture.o promote.o addEffectTable.o legalMoves.o \
	addEffect8.o addEffect8Table.o attackToPinned.o additionalLance.o
MOVE_CLASSIFIER_OBJS = check.o safeMove.o kingOpenMove.o canAttackInNMoves.o \
	blockLongEffect.o trapRook.o
RECORD_OBJS = record.o csa.o csaString.o kisen.o opening/openingBook.o psn.o \
	csaRecord.o compactBoard.o kanjiPrint.o 
SEARCH_OBJS = killerMoveTable.o bigramKillerMove.o \
	searchRecorder.o searchMoveSorter.o searchWindow.o \
	simpleHashTable.o  quiescenceSearch.o quiescenceLog.o \
	quiescenceGenerator.o timeControl.o categoryFlags.o \
	searchMoveSet.o threatmateState.o dualThreatmateState.o \
	recordStack.o searchState.o \
	simpleHashRecord.o quiescenceRecord.o searchMoveVector.o \
	mtdf.o alphaBeta.o nullWindowSearch.o plainNullWindowSearch.o \
	analyzer/dotAnalyzer.o analyzer/tableAnalyzer.o analyzer/recordSet.o \
	analyzer/dotAnalyzerAll.o analyzer/dotAnalyzerProof.o \
	analyzer/dotWriter.o analyzer/logWriter.o 
CHECKMATE_OBJS = dualCheckmateSearcher.o twinList.o pieceCost.o twinTable.o \
	simpleCheckHashTable.o arrayCheckHashTable.o visitedCounter.o \
	proofPieces.o disproofPieces.o fixedDepthSearcher.o \
	checkmateSearcher.o checkmateRecorder.o checkMove.o oracleDisprover.o \
	checkHashRecord.o checkMoveGenerator.o \
	oraclePool.o oraclePoolLastMove.o oracleProver.o oracleProverLight.o \
	proofDisproof.o dominanceTable.o checkMoveList.o \
	limitToCheckCount.o checkStack.o sameBoardList.o \
	checkmateIfCapture.o proofNumberTable.o king8Info.o \
	immediateCheckmate.o immediateCheckmateTable.o \
	analyzer/checkTableAnalyzer.o analyzer/showAllTree.o \
	analyzer/treeWriter.o analyzer/recordSet.o analyzer/treeTraverser.o \
	analyzer/proofTreeTraverser.o analyzer/disproofTreeTraverser.o \
	analyzer/proofTreeDepth.o \
	h_estimator/slowEval.o h_estimator/nearKing24.o h_estimator/nearKing24Squared.o h_estimator/effectKing24.o  \
	h_seed/features.o h_seed/nearKing24.o h_seed/seedMap.o \
	h_seed/effectKing24.o
NTESUKI_OBJS = pdNtesukiRecord.o pdNtesukiTable.o ntesukiMove.o ntesukiMoveList.o ntesukiMoveGenerator.o \
	dumpPdNtesukiTable.o ntesukiSearcher.o ntesukiCheckmateReason.o ntesukiSimulationSearcher.o \
	ntesukiMoveGeneratorAttack.o ntesukiMoveGeneratorDefense.o
CATEGORY_OBJS = standardMoveGenerator.o fWMoveGen.o takeBack.o check.o \
	capture.o escape.o promote.o addEffect.o ptypePosition.o \
	mate.o defense.o probTable.o kingEscape.o gold.o\
	pawn.o silver.o fullWidth.o ptypePtypeProbTable.o categoryUtil.o \
        attackDefenceAroundKing.o majorPiece.o moveEvaluation.o \
	bigramPosition.o knight.o breakThreatmate.o \
	analyzer/probOfEachCategory.o analyzer/categoryMoveVector.o 
STAT_OBJS = diagonalPreconditioner.o  iterativeLinearSolver.o \
	preconditioner.o matrixMultiplier.o sparseRegressionMultiplier.o \
	twoDimensionalStatistics.o histogram.o ratio.o activityCount.o \
	instanceMultiplier.o sparseInstance.o
EFFECT_UTIL_OBJS = additionalEffect.o effectUtil.o shadowEffect.o \
	neighboring8Direct.o neighboring25Direct.o sendOffPosition.o
GAME_PLAYING_OBJS = gameState.o computerPlayer.o csaLogger.o \
	gameManager.o gnuShogiClient.o csaClient.o cuiClient.o \
	openingBookTracer.o winCountTracer.o recordTracer.o \
	mtdfPlayer.o alphaBetaPlayer.o bookPlayer.o timeKeeper.o \
	csaTime.o weightTracer.o historyToTable.o searchPlayer.o \
	tableStack.o speculativeSearchPlayer.o
BRINKMATE_OBJS = searcher.o brinkmateTable.o brinkmateState.o \
	threatmatePool.o
THREATMATE_OBJS = kfendPredictor.o richPredictor.o

SRCS = $(patsubst %.o,%.cc,$(OBJS))
DEPS = $(patsubst %.cc,.deps/%.cc.d,$(SRCS))

ifeq ($(USE_GCH),yes)
HEADER_DEPS = $(patsubst %,.deps/%.d,$(HEADERS))
endif

-include $(DEPS) $(HEADER_DEPS)

libosl.a : $(OBJS)
	-mkdir .objs
	(cd .objs; for o in $(OBJS); do \
	  target=`echo $$o|sed -e 's/\//-/g'`; \
	  if [ ! -f $$target ]; then \
	    ln -s ../$$o $$target; \
	  fi; \
	done)
	$(ARC) $@ $(patsubst %,.objs/%,$(subst /,-,$(OBJS)))
	-$(RANLIB) $@

### 今まであったファイルが消えた時に必要 (ファイル名の変更など)
light-clean:
	-rm -rf .deps .objs .gch 
	-rm -f libosl.a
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
