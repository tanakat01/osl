OSL_HOME = ..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

# CSAFILES = $(OSL_HOME)/data/kifdat
CSAFILES = $(shell dirname `pwd`)/data/kifdat


LOADLIBES = -losl -lcppunit -lm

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
CXXFLAGS = -DCSAFILES=\"$(CSAFILES)\" $(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : 
	$(MAKE) update-lib
	$(MAKE) test-target
test-target: testBoard testSearch testAll testCategory testOpening
update-lib:
	cd $(OSL_HOME)/lib; $(MAKE)

BOARD_OBJS = boardTest.o ptypeTest.o maskTest.o \
	moveSorterTest.o playerTest.o pieceTest.o \
	pieceMaskTest.o centering3x3.t.o neighboring8.t.o \
	kanjiPrintTest.o fixedCapacityVectorTest.o compositEvalTest.o  \
	piecePairEvalTest.o \
	evalTest.o pieceEval.t.o pawnMaskState.t.o bitXmaskTest.o hashTest.o \
	boardKey.t.o \
	directionTest.o effectTest.o fixedProbabilityMovesTest.o \
	carray.t.o carray2dTest.o moveMapTest.o pieceStand.t.o pieceStandIO.t.o \
	progress.t.o moveOrder.t.o \
	ptypeListTest.o moveStackTest.o effectUtil.t.o moveSignatureTest.o \
	liberty8Test.o pathEncoding.t.o moveLogProbVector.t.o \
	repetitionCounter.t.o \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	$(patsubst %.o,move_classifier/%.o,$(MOVE_CLASSIFIER_OBJS)) \
	$(patsubst %.o,move_order/%.o,$(MOVE_ORDER_OBJS)) \
	move_action/safeFilter.t.o \
	$(patsubst %.o,utility/%.o,$(UTILITY_OBJS)) 
RECORD_OBJS = csaTest.o recordTest.o kisenTest.o psn.t.o
MOVE_GENERATOR_OBJS = allMovesTest.o addEffectTest.o captureTest.o \
  escapeMovesTest.o promoteTest.o # addEffectWithoutEffectTest.o   
MOVE_CLASSIFIER_OBJS = checkTest.o kingOpenMoveTest.o safeMoveTest.o \
	pawnDropCheckmate.t.o attackDefenceAroundKing.t.o
MOVE_ORDER_OBJS = promotion.t.o cheapPtype.t.o
UTILITY_OBJS = pin.t.o additionalEffect.t.o unblockableCheck.t.o

SEARCH_OBJS = mtdfTest.o problems.o simpleHashRecord.t.o \
	searchRecorderTest.o simpleHashTableTest.o \
	mtdfSimpleHashTableTest.o mtdfIterativeDeepeningTest.o \
	mtdfCaptureCheckIDTest.o mtdfdebug.o \
	quiescenceSearch.t.o quiescenceRecord.t.o \
	analyzer/dotAnalyzer.t.o analyzer/dotAnalyzerProof.t.o 
CHECKMATE_OBJS = dualCheckmateSearcher.t.o proofDisproof.t.o \
	checkHashRecordTest.o oracleProverTest.o oracleDisproverTest.o \
	oracleProverLastMove.t.o proofPieces.t.o \
	arrayCheckHashTableTest.o checkMoveGenerator.t.o \
	dominanceTable.t.o sameBoardList.t.o pawnCheckmateMoves.t.o \
	checkmateSearcherTest.o checkmateSearcherArrayTable.t.o \
	checkmateSearcherPlain.t.o checkmateSearcherDominanceTable.t.o \
	analyzer/proofTreeDepth.t.o \
	h_estimator/nearKing24.t.o h_estimator/nearKing24Squared.t.o h_estimator/effectKing24.t.o \
	h_seed/nearKing24.t.o
# ?	fixedDepthSearcher.t.o 
NTESUKI_OBJS = idNtesukiResult.t.o idNtesukiRecord.t.o idNtesukiTable.t.o \
        pdNtesukiResult.t.o pdNtesukiRecord.t.o pdNtesukiTable.t.o \
	idntesuki.t.o dfpnntesuki.t.o dfpnntesukiNopass.t.o ntesukiMoveGenerator.t.o
GAME_PLAYING_OBJS = recordTracer.t.o bookPlayer.t.o csaClient.t.o gnuShogiClient.t.o

# hashBoardEffectCheckmate.t.o
CATEGORY_OBJS = kingEscape.t.o check.t.o fWMoveGen.t.o \
	standardMoveGenerator.t.o defense.t.o
OPENING_OBJS = openingBookTest.o

MISC_OBJS = alarm.t.o

# qualified objects
Q_SEARCH_OBJS = $(patsubst %.o,search/%.o,$(SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(CHECKMATE_OBJS)) \
	$(patsubst %.o,ntesuki/%.o,$(NTESUKI_OBJS)) \
	$(patsubst %.o,game_playing/%.o,$(GAME_PLAYING_OBJS))
Q_CATEGORY_OBJS = $(patsubst %.o,category/%.o,$(CATEGORY_OBJS))

TEST_OBJS = $(BOARD_OBJS) $(Q_SEARCH_OBJS) $(Q_CATEGORY_OBJS) $(OPENING_OBJS) $(MISC_OBJS)
OBJS = testAll.o $(TEST_OBJS)
SRCS = $(patsubst %.o,%.cc,$(OBJS))

$(OSL_LIB_DIR)/libosl.a:
	cd $(OSL_LIB_DIR); $(MAKE) libosl.a

mt%Test: mt%Test.o $(OSL_LIB_DIR)/libosl.a testOne.o search/mtdfdebug.o search/problems.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< search/mtdfdebug.o search/problems.o $(LDFLAGS) $(LOADLIBES) 
%Test: %Test.o $(OSL_LIB_DIR)/libosl.a testOne.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< $(LDFLAGS) $(LOADLIBES) 
%.t: %.t.o $(OSL_LIB_DIR)/libosl.a testOne.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< $(LDFLAGS) $(LOADLIBES) 
# make binary forcibly adding -O0 flags so that gdb can well trace the program
mt%Test.gdb: mt%Test.o $(OSL_LIB_DIR)/libosl.a mtdfdebug.cc
	$(CXX) $(CXXFLAGS) -o $@ -O0 testOne.cc mtdfdebug.cc $< $(LDFLAGS) $(LOADLIBES) 
%Test.gdb: %Test.cc %Test.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(CXXFLAGS) -o $@ -O0 testOne.cc $< $(LDFLAGS) $(LOADLIBES) 
%.t.gdb: %.t.cc %.t.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(CXXFLAGS) -o $@ -O0 testOne.cc $< $(LDFLAGS) $(LOADLIBES) 

-include $(patsubst %.cc,.deps/%.cc.d,$(SRCS))

testAll: $(OBJS) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) $(LOADLIBES) 
testLong: testOne.o $(TEST_OBJS) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ testOne.o $(TEST_OBJS) $(LOADLIBES) 

testBoard: $(BOARD_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(BOARD_OBJS) testAll.o  $(LOADLIBES) 
testSearch: $(Q_SEARCH_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(Q_SEARCH_OBJS) testAll.o $(LOADLIBES) 
testCategory: $(Q_CATEGORY_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(Q_CATEGORY_OBJS) testAll.o $(LOADLIBES) 
testOpening: $(OPENING_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(OPENING_OBJS) testAll.o  $(LOADLIBES) 

light-clean:
	-rm -rf .deps 
clean: light-clean
	-rm -f core *.o $(OBJS) $(PROGNAME) nohup.out checkmate.log
distclean: clean 
	rm -f *~
