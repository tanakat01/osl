OSL_HOME = ..
-include $(OSL_HOME)/makefile.local
-include makefile.local
include $(OSL_HOME)/makefile.conf

ifdef RELEASE
else
DEBUG = true
endif

LOADLIBES = -losl -lcppunit -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O0  -DDEBUG
else
PROF = -w1 -O2 -ipo_c -ipo_obj -unroll8 -DNDEBUG
# -prof_use
endif
LDFLAGS +=  -L/opt/intel/compiler70/ia32/lib
INCLUDES += -I /usr/local/include
else
ifdef DEBUG
CXXOPTFLAGS ?=  -O0
PROF = -pipe -Wall -march=$(CPUTYPE) $(CXXOPTFLAGS) -g -DDEBUG 
else
CXXOPTFLAGS =  -O2 
PROF = -pipe -Wall -march=$(CPUTYPE) $(CXXOPTFLAGS) -march=$(CPUTYPE) -fomit-frame-pointer -finline-limit=2000 -DNDEBUG
endif
LDFLAGS +=  -L$(CXX_HOME)/lib -Wl,-rpath,$(CXX_HOME)/lib
endif

ifdef PROFILE
CXXOPTFLAGS =  -O2 
PROF = -Wall $(CXXOPTFLAGS) -march=$(CPUTYPE) -finline-limit=1200 -DNDEBUG -pg
endif
CXXFLAGS =  $(PROF) $(INCLUDES)

all : testBoard testSearch testAll testCategory

BOARD_OBJS = generateAllMovesTest.o generateAddEffectMovesTest.o \
	generateAddEffectMovesWithoutEffectTest.o \
	generateEscapeMovesTest.o boardTest.o ptypeTest.o \
	moveSorterTest.o playerTest.o pieceTest.o \
	mtdfRecorderTest.o simpleHashTableTest.o tableUtilTest.o \
	kanjiPrintTest.o fixedCapacityVectorTest.o compositEvalTest.o  \
	generateCaptureMovesTest.o piecePairEvalTest.o \
	evalTest.o pieceEval.t.o bitSimpleStateTest.o bitXmaskTest.o hashTest.o \
	csaTest.o directionTest.o effectTest.o fixedProbabilityMovesTest.o \
	kisenTest.o recordTest.o carray2dTest.o moveMapTest.o pieceStandTest.o \
	boardBitMaskTest.o progress.t.o \
	ptypeListTest.o moveStackTest.o effectUtil.t.o moveSignatureTest.o
SEARCH_OBJS = mtdfTest.o proofDisProofTest.o dualCheckMateSearcherTest.o \
	mtdfSimpleHashTableTest.o mtdfIterativeDeepeningTest.o \
	mtdfCaptureCheckIDTest.o compositMtdfCaptureCheckIDTest.o mtdfdebug.o \
	checkHashRecordTest.o oracleProverTest.o arrayCheckHashTableTest.o \
	checkmateSearcherTest.o quiescenceSearch.t.o
# mtdfCaptureCheckTest.o mtdfCaptureCheckTableTest.o 
PPAIR_OBJS = $(patsubst %.o,ppair/%.o,$(PLAIN_PPAIR_OBJS))
PLAIN_PPAIR_OBJS = pairDifferenceTest.o
CATEGORY_OBJS = $(patsubst %.o,category/%.o,$(PLAIN_CATEGORY_OBJS))
PLAIN_CATEGORY_OBJS = kingEscape.t.o check.t.o fWMoveGen.t.o \
	standardMoveGenerator.t.o

OBJS = testAll.o $(BOARD_OBJS) $(SEARCH_OBJS) $(PPAIR_OBJS) $(CATEGORY_OBJS)
SRCS = $(patsubst %.o,%.cc,$(OBJS))

mt%Test: mt%Test.o $(OSL_LIB_DIR)/libosl.a testOne.o mtdfdebug.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< mtdfdebug.o $(LDFLAGS) $(LOADLIBES) 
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

-include $(patsubst %.cc,.deps/%.d,$(SRCS))

testAll: $(OBJS) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) $(LOADLIBES) 
testBoard: $(BOARD_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(BOARD_OBJS) testAll.o  $(LOADLIBES) 
testSearch: $(SEARCH_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(SEARCH_OBJS) testAll.o $(LOADLIBES) 
testPPair: $(PPAIR_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(PPAIR_OBJS) testAll.o $(LOADLIBES) 
testCategory: $(CATEGORY_OBJS) testAll.o $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(LDFLAGS) -o $@ $(CATEGORY_OBJS) testAll.o $(LOADLIBES) 

clean: 
	rm -f core *.o $(PROGNAME) nohup.out
	-rm -rf .deps
distclean: clean 
	rm -f *~
