# Makefile.mf

CXX      = g++
# CXX = icc
#
ifdef RELEASE
else
DEBUG = true
endif

OSL_ADD_INCLUDE_DIR=../include
OSL_INCLUDE_DIR=$(OSL_ADD_INCLUDE_DIR)/osl
OSL_LIB_DIR=../lib
INCLUDES = -I$(OSL_ADD_INCLUDE_DIR)

LDFLAGS =  -L$(OSL_LIB_DIR)
LOADLIBES = $(OSL_LIB_DIR)/libosl.a -lcppunit -lm 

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
CXXOPTFLAGS =  -O0
PROF = -pipe -Wall $(CXXOPTFLAGS) -g -DDEBUG 
else
CXXOPTFLAGS =  -O2 
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=athlon -fomit-frame-pointer -finline-limit=2000 -DNDEBUG
# PROF = -Wall  -O6 -march=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall  -O3 -finline-limit=9600 -DNDEBUG
endif
LDFLAGS +=  -L/usr/local/lib -Wl,-rpath,/usr/local/lib
endif

ifdef PROFILE
CXXOPTFLAGS =  -O2 
PROF = -Wall $(CXXOPTFLAGS) -march=athlon -finline-limit=1200 -DNDEBUG -pg
endif
CXXFLAGS =  $(PROF) $(INCLUDES)

all : testBoard testSearch testAll

BOARD_OBJS = generateAllMovesTest.o generateAddEffectMovesTest.o \
	generateEscapeMovesTest.o boardTest.o ptypeTest.o \
	moveSorterTest.o playerTest.o pieceTest.o \
	mtdfRecorderTest.o simpleHashTableTest.o tableUtilTest.o \
	captureCheckMoveGenTest.o kingEscapeMovesTest.o \
        captureEscapeMoveGenTest.o otherMoveGenTest.o \
	kanjiPrintTest.o fixedCapacityVectorTest.o compositEvalTest.o  \
	generateCaptureMovesTest.o piecePairEvalTest.o \
	evalTest.o bitSimpleStateTest.o bitXmaskTest.o hashTest.o \
	csaTest.o directionTest.o effectTest.o fixedProbabilityMovesTest.o \
	kisenTest.o recordTest.o carray2dTest.o moveMapTest.o pieceStandTest.o \
	ptypeListTest.o
SEARCH_OBJS = mtdfTest.o proofDisProofTest.o dualCheckMateSearcherTest.o \
	mtdfSimpleHashTableTest.o mtdfIterativeDeepeningTest.o \
	mtdfCaptureCheckIDTest.o compositMtdfCaptureCheckIDTest.o mtdfdebug.o \
	checkHashRecordTest.o oracleProverTest.o arrayCheckHashTableTest.o \
	checkmateSearcherTest.o 
# mtdfCaptureCheckTest.o mtdfCaptureCheckTableTest.o 
PPAIR_OBJS = $(patsubst %.o,ppair/%.o,$(PLAIN_PPAIR_OBJS))
PLAIN_PPAIR_OBJS = pairDifferenceTest.o

OBJS = testAll.o $(BOARD_OBJS) $(SEARCH_OBJS) $(PPAIR_OBJS)
SRCS = $(patsubst %.o,%.cc,$(OBJS))

# by kaneko@graco.c.u-tokyo.ac.jp
# 2002/12/11

GXX=g++

.deps/%.d: %.cc
	if [ ! -d `dirname $@` ]; then mkdir -p `dirname $@`; fi; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/^.*\.o[ :]*/$(subst /,\/,$(<:.cc=.o)) $(subst /,\/,$@) : /g' > $@; \
		  sync; [ -s $@ ] || rm -f $@ 
# [ -s $@ ] || rm -f $@ を使うとたまに(タイミングの関係で?)無限ループになる

mt%Test: mt%Test.o $(OSL_LIB_DIR)/libosl.a testOne.o mtdfdebug.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< mtdfdebug.o $(LDFLAGS) $(LOADLIBES) 
%Test: %Test.o $(OSL_LIB_DIR)/libosl.a testOne.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< $(LDFLAGS) $(LOADLIBES) 
# make binary forcibly adding -O0 flags so that gdb can well trace the program
mt%Test.gdb: mt%Test.o $(OSL_LIB_DIR)/libosl.a mtdfdebug.cc
	$(CXX) $(CXXFLAGS) -o $@ -O0 testOne.cc mtdfdebug.cc $< $(LDFLAGS) $(LOADLIBES) 
%Test.gdb: %Test.cc %Test.o $(OSL_LIB_DIR)/libosl.a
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

clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
