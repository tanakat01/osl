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

# INCLUDES =  -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/
L_FLAGS =  -L$(OSL_LIB_DIR)
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl
L_POSTFLAGS = -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O0  -DDEBUG
else
PROF = -w1 -O2 -ipo_c -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler70/ia32/lib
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
L_FLAGS +=  -L/usr/local/lib -Wl,-rpath,/usr/local/lib
endif

ifdef PROFILE
CXXOPTFLAGS =  -O2 
PROF = -Wall $(CXXOPTFLAGS) -march=athlon -finline-limit=1200 -DNDEBUG -pg
endif
CXXFLAGS =  $(PROF) $(INCLUDES)

all : testAll

OBJS = testAll.o generateAllMovesTest.o boardTest.o ptypeTest.o playerTest.o pieceTest.o \
	generateAddEffectMovesTest.o bitSimpleStateTest.o recordTest.o csaTest.o directionTest.o \
	effectTest.o fixedProbabilityMovesTest.o hashTest.o evalTest.o mtdfTest.o generateEscapeMovesTest.o \
	mtdfRecorderTest.o simpleHashTableTest.o mtdfSimpleHashTableTest.o mtdfIterativeDeepeningTest.o \
	moveSorterTest.o piecePairEvalTest.o \
	captureCheckMoveGenTest.o mtdfCaptureCheckTest.o mtdfCaptureCheckTableTest.o \
	mtdfCaptureCheckIDTest.o kingEscapeMovesTest.o \
        captureEscapeMoveGenTest.o otherMoveGenTest.o \
	kanjiPrintTest.o fixedCapacityVectorTest.o \
	piecePairMtdfCaptureCheckIDTest.o compositEvalTest.o 
# checkmateSearcherTest.o 

# composit にしないと探索してもしょうがないので
# piecePairMtdfIDTest.o 


SRCS = $(patsubst %.o,%.cc,$(OBJS))

# by kaneko@graco.c.u-tokyo.ac.jp
# 2002/12/11

GXX=g++

.deps/%.d: %.cc
	mkdir .deps > /dev/null 2>&1; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/\($$*\)\.o[ :]*/\1.o $(subst /,\/,$@) : /g' > $@; \
		  [ -s $@ ] || rm -f $@

%Test: %Test.o $(OSL_LIB_DIR)/libosl.a testOne.o
	$(CXX) $(CXXFLAGS) -o $@ testOne.o $< $(L_FLAGS) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit
# make binary forcibly adding -O0 flags so that gdb can well trace the program
%Test.gdb: %Test.cc %Test.o
	$(CXX) $(CXXFLAGS) -o $@ -O0 testOne.cc $< $(L_FLAGS) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit

-include $(patsubst %.cc,.deps/%.d,$(SRCS))

testAll: $(OBJS) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(L_FLAGS) -o $@ $(OBJS) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit

clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
