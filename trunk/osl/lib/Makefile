OSL_HOME = ..
-include $(OSL_HOME)/makefile.local
-include makefile.local

# Makefile.mf
 ARC = ar rc
 RANLIB = ranlib

 OSL_ADD_INCLUDE_DIR=$(OSL_HOME)/include
 OSL_INCLUDE_DIR=$(OSL_ADD_INCLUDE_DIR)/osl

CPUTYPE ?= athlon
GXX ?= g++
CXX ?= $(GXX)
# CXX = icc
#
# type (cd osl/release; make) to build optimized library
ifdef RELEASE
else
DEBUG = true
endif

INCLUDES = -I$(OSL_ADD_INCLUDE_DIR)
ifdef CXX_HOME
INCLUDES += -I$(CXX_HOME)/include
endif

ifdef PROFILE
PROF = -g -pg
endif

ifeq ($(CXX),icc)
INCLUDES += -I/usr/local/include
ifdef DEBUG
CXXOPTFLAGS ?= -O
OTHERFLAGS = -w1 -DDEBUG
else
CXXOPTFLAGS = -O3 -ipo_c -ipo_obj -unroll8
OTHERFLAGS =  -w1 -DNDEBUG
#-wp_ipo -prof_use
endif
else
OTHERFLAGS =  -pipe -Wall -g -DDEBUG
ifdef DEBUG
CXXOPTFLAGS ?= -O0 -march=$(CPUTYPE)
else
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops -march=$(CPUTYPE) -finline-limit=8000
ifndef PROF
CXXOPTFLAGS += -fomit-frame-pointer
endif
OTHERFLAGS +=  -Winline
#-finline-limit=600
endif
endif

CXXFLAGS =  $(CXXOPTFLAGS) $(OTHERFLAGS) $(PROF) $(INCLUDES)

%.s: %.cc %.o
	$(CXX) -S $(CXXFLAGS) $<

all : libosl.a

OBJS = 	generateAddEffectMoves.o generateAllMoves.o generateEscapeMoves.o \
	generateCaptureMoves.o generateAddEffectMovesWithoutEffect.o\
	generateOpenMoves.o \
	ptype.o position.o player.o board.o bitXmask.o piece.o record.o csa.o \
	csaString.o move.o direction.o  positionCompressor.o \
	effect.o effectPass.o numBitmapEffect.o kanjiPrint.o moveSorter.o \
	rotBitmapEffect.o xmmEffect.o hash.o openingBook.o pieceEval.o \
	progress.o checkTableAnalyzer.o \
	moveLogProb.o mtdfRecorder.o bitSimpleState.o evalHashEffectState.o \
	simpleHashTable.o kisen.o fullWidth.o  kingEscapeMoves.o \
	captureCheckMoveGen.o numEffectState.o hashEffectState.o \
	moveVector.o moveLogProbVector.o killerMoveTable.o \
	piecePairEval.o pairEvalHashEffectState.o \
	simpleCheckHashTable.o arrayCheckHashTable.o compositEvalHashEffectState.o\
	limitToCheckCount.o checkmateSearcher.o checkMateRecorder.o \
	checkHashRecord.o checkMoveGenerator.o oraclePool.o oracleProver.o \
	dualCheckMateSearcher.o pieceStand.o \
	captureEscapeMoveGen.o otherMoveGen.o tableAnalyzer.o  \
	boardEffectState.o pieceVector.o proofDisProof.o otherProbTable.o \
	$(patsubst %.o,ppair/%.o,$(PPAIR_OBJS))
# 対戦では使わないので libosl からは分けるべき?
PPAIR_OBJS = probability.o table.o pairDifference.o
SRCS = $(patsubst %.o,%.cc,$(OBJS))

.deps/%.d: %.cc
	if [ ! -d `dirname $@` ]; then mkdir -p `dirname $@`; fi; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed -e 's/^.*\.o[ :]*/$(subst /,\/,$(<:.cc=.o)) $(subst /,\/,$@) : /g' -e 's/..\/lib\///' > $@; \
		  sync; [ -s $@ ] || rm -f $@

-include $(patsubst %.cc,.deps/%.d,$(SRCS))

libosl.a : $(OBJS)
	-rm $@
	$(ARC) libosl.a $(OBJS)
	-$(RANLIB) libosl.a


clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~

