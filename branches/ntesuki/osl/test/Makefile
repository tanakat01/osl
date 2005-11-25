OSL_HOME = ..
-include makefile.local
-include $(OSL_HOME)/makefile.local
-include $(OSL_HOME)/makefile.conf

#OSL_DATADIR = $(OSL_HOME)/data
OSL_DATADIR = $(shell dirname `pwd`)/data/
CSAFILES = $(OSL_DATADIR)kifdat/

LOADLIBES += -losl -lcppunit -lboost_thread $(LDLIBS)

ifeq ($(CXX),icc)
PROF = -w1 -O0  -DDEBUG
else
# gcc
CXXOPTFLAGS ?=  -O0
ifdef DEBUG
CXXOPTFLAGS =  -O0
endif
PROF = -pipe -Wall -Werror $(CPUOPTION) $(CXXOPTFLAGS) $(DEBUGFLAGS) -DDEBUG 

ifdef PROFILE
CXXOPTFLAGS =  -O2 
PROF = -Wall -Werror $(CXXOPTFLAGS) $(CPUOPTION) -finline-limit=1200 -DNDEBUG -pg
endif
endif
CXXFLAGS = -DCSAFILES=\"$(CSAFILES)\" \
	-DOSL_DATADIR=\"$(OSL_DATADIR)\" $(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : 
	$(MAKE) update-lib
	$(MAKE) test-target
test-target: testBoard testSearch testNtesuki testAll testCategory testOpening
update-lib:
	cd $(OSL_HOME)/lib; $(MAKE)

BOARD_OBJS = board.t.o ptype.t.o player.t.o piece.t.o move.t.o direction.t.o \
	centering3x3.t.o centering5x3.t.o neighboring8.t.o ptypeList.t.o \
	pathEncoding.t.o pieceStand.t.o pieceStandIO.t.o repetitionCounter.t.o \
	container/pieceMask.t.o container/bitXmask.t.o \
	container/linearMoveMap.t.o container/moveStack.t.o \
	container/moveLogProbVector.t.o \
	misc/fixedCapacityVector.t.o misc/carray.t.o misc/carray2d.t.o \
	misc/mask.t.o \
	eval/evalState.t.o eval/pieceEval.t.o eval/progressEval.t.o  \
	eval/eachPlayerAttackDefense.t.o \
	eval/ppair/piecePairIndex.t.o eval/ppair/piecePairRawEval.t.o \
	eval/ppair/piecePairPieceEval.t.o eval/eachPlayerPieceEval.t.o \
	eval/endgame/attackKing.t.o eval/endgame/defenseKing.t.o \
	eval/endgame/attackDefense.t.o \
	state/simpleState.t.o \
	state/pawnMaskState.t.o state/simpleHashState.t.o \
	state/numEffectState.t.o effect/moveSignature.t.o \
	effect/liberty8.t.o \
	hash/boardKey.t.o hash/hashKey.t.o \
	progress/ptypeProgress.t.o progress/effect5x3.t.o \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	$(patsubst %.o,move_classifier/%.o,$(MOVE_CLASSIFIER_OBJS)) \
	$(patsubst %.o,move_order/%.o,$(MOVE_ORDER_OBJS)) \
	move_action/safeFilter.t.o \
	$(patsubst %.o,effect_util/%.o,$(EFFECT_UTIL_OBJS)) \
	$(patsubst %.o,threatmate/%.o,$(THREATMATE_OBJS)) 
RECORD_OBJS = csa.t.o record.t.o kisen.t.o psn.t.o kanjiPrint.t.o 
MOVE_GENERATOR_OBJS = allMoves.t.o addEffect.t.o capture.t.o \
  escapeMoves.t.o promote.t.o kingWalk.t.o dropAroundKing8.t.o \
  openKingRoad.t.o captureEffectToAroundKing8.t.o safeDropMajorPiece.t.o \
	addEffect8.t.o attackToPinned.t.o addEffect8Defense.t.o
MOVE_CLASSIFIER_OBJS = check.t.o kingOpenMove.t.o safeMove.t.o \
	pawnDropCheckmate.t.o attackDefenceAroundKing.t.o \
	blockLongEffect.t.o trapRook.t.o 
MOVE_ORDER_OBJS = promotion.t.o cheapPtype.t.o captureSort.t.o \
	captureEstimation.t.o
EFFECT_UTIL_OBJS = pin.t.o additionalEffect.t.o unblockableCheck.t.o \
	effectUtil.t.o sendOffPosition.t.o
THREATMATE_OBJS = kfendPredictor.t.o richPredictor.t.o
SEARCH_OBJS = mtdf.t.o problems.o simpleHashRecord.t.o fixedEval.t.o \
	searchRecorder.t.o simpleHashTable.t.o searchMoveSorter.t.o \
	mtdfSimpleHashTable.t.o mtdfIterativeDeepening.t.o \
	mtdfRpID.t.o mtdfdebug.o progressMtdfRpID.t.o \
	threatmateState.t.o dualThreatmateState.t.o \
	quiescenceSearch.t.o quiescenceRecord.t.o quiescenceGenerator.t.o \
	dominanceCheck.t.o bigramKillerMove.t.o  sacrificeCheck.t.o \
	shouldPromoteCut.t.o searchMoveVector.t.o \
	analyzer/dotAnalyzer.t.o analyzer/dotAnalyzerProof.t.o \
	analyzer/tableAnalyzer.t.o 
CHECKMATE_OBJS = dualCheckmateSearcher.t.o proofDisproof.t.o \
	checkHashRecord.t.o oracleProver.t.o oracleDisprover.t.o \
	oracleProverLight.t.o oracleProverLastMove.t.o proofPieces.t.o \
	arrayCheckHashTable.t.o checkMoveGenerator.t.o \
	dominanceTable.t.o sameBoardList.t.o pawnCheckmateMoves.t.o \
	checkmateSearcher.t.o checkmateSearcherArrayTable.t.o \
	checkmateSearcherPlain.t.o checkmateSearcherDominanceTable.t.o \
	fixedDepthSearcher.t.o checkmateIfCapture.t.o \
	immediateCheckmate.t.o proofNumberTable.t.o \
	analyzer/proofTreeDepth.t.o \
	h_estimator/nearKing24.t.o h_estimator/nearKing24Squared.t.o h_estimator/effectKing24.t.o \
	h_seed/nearKing24.t.o
NTESUKI_OBJS = pdNtesukiResult.t.o pdNtesukiRecord.t.o pdNtesukiTable.t.o \
	ntesukiCheckmateReason.t.o \
	ntesukiMoveGenerator.t.o ntesukiSearcher.t.o ntesukiSimulationSearcher.t.o \
	oracleProverLight.t.o proofDisproofPieces.t.o
#idntesuki.t.o  idNtesukiResult.t.o idNtesukiRecord.t.o idNtesukiTable.t.o 
GAME_PLAYING_OBJS = recordTracer.t.o bookPlayer.t.o csaClient.t.o \
	gnuShogiClient.t.o historyToTable.t.o searchPlayer.t.o \
	gameState.t.o mtdfPlayer.t.o alphaBetaPlayer.t.o
CATEGORY_OBJS = kingEscape.t.o check.t.o fWMoveGen.t.o \
	standardMoveGenerator.t.o defense.t.o capture.t.o \
	bigram.t.o pawn.t.o gold.t.o majorPiece.t.o
OPENING_OBJS = openingBook.t.o

MISC_OBJS = misc/alarm.t.o

# qualified objects
Q_SEARCH_OBJS = $(patsubst %.o,search/%.o,$(SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(CHECKMATE_OBJS)) \
	$(patsubst %.o,game_playing/%.o,$(GAME_PLAYING_OBJS)) 
Q_NTESUKI_OBJS = $(patsubst %.o,ntesuki/%.o,$(NTESUKI_OBJS))
Q_CATEGORY_OBJS = $(patsubst %.o,category/%.o,$(CATEGORY_OBJS))
Q_OPENING_OBJS = $(patsubst %.o,record/opening/%.o,$(OPENING_OBJS))
TEST_OBJS = $(BOARD_OBJS) $(Q_SEARCH_OBJS) $(Q_CATEGORY_OBJS) $(Q_OPENING_OBJS) \
 $(MISC_OBJS) $(Q_NTESUKI_OBJS)
OBJS = testAll.o $(TEST_OBJS)
SRCS = $(patsubst %.o,%.cc,$(OBJS))

$(OSL_LIB_DIR)/libosl.a:
	cd $(OSL_LIB_DIR); $(MAKE) libosl.a

mt%.t: mt%.t.o $(OSL_LIB_DIR)/libosl.a testOne.o search/mtdfdebug.o search/problems.o
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(CXXFLAGS) -o $(OUTPUTPREFIX)$@ testOne.o $< search/mtdfdebug.o search/problems.o $(LDFLAGS) $(LOADLIBES) 
progressMt%.t: progressMt%.t.o $(OSL_LIB_DIR)/libosl.a testOne.o search/mtdfdebug.o search/problems.o
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(CXXFLAGS) -o $(OUTPUTPREFIX)$@ testOne.o $< search/mtdfdebug.o search/problems.o $(LDFLAGS) $(LOADLIBES) 
%.t: %.t.o $(OSL_LIB_DIR)/libosl.a testOne.o
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(CXXFLAGS) -o $(OUTPUTPREFIX)$@ testOne.o $< $(LDFLAGS) $(LOADLIBES) 
# make binary forcibly adding -O0 flags so that gdb can well trace the program
mt%.t.gdb: mt%.t.o $(OSL_LIB_DIR)/libosl.a mtdfdebug.cc
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(CXXFLAGS) -o $(OUTPUTPREFIX)$@ -O0 testOne.cc mtdfdebug.cc $< $(LDFLAGS) $(LOADLIBES) 
%.t.gdb: %.t.cc %.t.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(CXXFLAGS) -o $(OUTPUTPREFIX)$@ -O0 testOne.cc $< $(LDFLAGS) $(LOADLIBES) 

-include $(patsubst %.cc,.deps/%.cc.d,$(SRCS))

testAll: $(OBJS) $(OSL_LIB_DIR)/libosl.a
	mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(OBJS) $(LOADLIBES) 
testLong: testOne.o $(TEST_OBJS) $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ testOne.o $(TEST_OBJS) $(LOADLIBES) 

testBoard: $(BOARD_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(BOARD_OBJS) testAll.o  $(LOADLIBES) 
testSearch: $(Q_SEARCH_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(Q_SEARCH_OBJS) testAll.o $(LOADLIBES) 
testNtesuki: $(Q_NTESUKI_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(Q_NTESUKI_OBJS) testAll.o $(LOADLIBES) 
testCategory: $(Q_CATEGORY_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(Q_CATEGORY_OBJS) testAll.o $(LOADLIBES) 
testOpening: $(Q_OPENING_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	-@mkdir -p `dirname $(OUTPUTPREFIX)$@` > /dev/null 2>&1
	$(CXX) $(LDFLAGS) -o $(OUTPUTPREFIX)$@ $(Q_OPENING_OBJS) testAll.o  $(LOADLIBES) 

light-clean:
	-rm -rf .deps 
clean: light-clean
	-rm -f core *.o $(OBJS) $(PROGNAME) nohup.out checkmate.log
distclean: clean 
	rm -f *~
