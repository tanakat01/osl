OSL_HOME = ..
include $(OSL_HOME)/makefile.conf
-include $(OSL_HOME)/makefile.local
-include makefile.local

# type (cd osl/release; make) to build optimized library
ifdef RELEASE
else
DEBUG = true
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
OTHERFLAGS = -pipe -Wall -g -march=$(CPUTYPE)
ifdef DEBUG
CXXOPTFLAGS ?= -O0 -DDEBUG 
else
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops -finline-limit=8000 -DNDEBUG
ifndef PROF
CXXOPTFLAGS += -fomit-frame-pointer
endif
OTHERFLAGS +=  -Winline
#-finline-limit=600
endif
endif

CXXFLAGS = -DOSL_HOME=\"`pwd`/..\" $(CXXOPTFLAGS) $(OTHERFLAGS) $(PROF) $(INCLUDES)

all : phony-mkdir libosl.a

OBJS = 	\
	$(patsubst %.o,move_generator/%.o,$(MOVE_GENERATOR_OBJS)) \
	addEffectTable.o doUndoMoveLock.o \
	ptype.o position.o player.o board.o bitXmask.o piece.o \
	move.o direction.o  positionCompressor.o pieceMask.o \
	effectPass.o numBitmapEffect.o kanjiPrint.o moveSorter.o \
	hash.o pieceEval.o \
	progress.o \
	moveLogProb.o bitSimpleState.o evalHashEffectState.o \
	moveStack.o \
	numEffectState.o hashEffectState.o \
	moveVector.o moveLogProbVector.o \
	piecePairEval.o pairEvalHashEffectState.o \
	simpleBoard.o moveSignature.o \
	compositEvalHashEffectState.o \
	pieceStand.o \
	pieceVector.o ptypeOPositionVector.o \
	boardBitMask.o effectUtil.o \
	signatureEffect.o \
	effect_action/showEffect.o \
	$(patsubst %.o,record/%.o,$(RECORD_OBJS)) \
	$(patsubst %.o,search/%.o,$(SEARCH_OBJS)) \
	$(patsubst %.o,checkmate/%.o,$(CHECKMATE_OBJS)) \
	$(patsubst %.o,ppair/%.o,$(PPAIR_OBJS)) \
	$(patsubst %.o,category/%.o,$(CATEGORY_OBJS)) \
	$(patsubst %.o,stat/%.o,$(STAT_OBJS))

MOVE_GENERATOR_OBJS = open.o addEffect.o drop.o allMoves.o escape.o \
	pieceOnBoard.o capture.o addEffectWithoutEffect.o
RECORD_OBJS = record.o csa.o csaString.o kisen.o openingBook.o 
SEARCH_OBJS = killerMoveTable.o searchRecorder.o \
	simpleHashTable.o  \
	tableAnalyzer.o quiescenceSearch.o 
CHECKMATE_OBJS = \
	simpleCheckHashTable.o arrayCheckHashTable.o \
	checkmateSearcher.o checkMateRecorder.o \
	checkHashRecord.o checkMoveGenerator.o oraclePool.o oracleProver.o \
	dualCheckMateSearcher.o proofDisProof.o \
	checkTableAnalyzer.o limitToCheckCount.o
PPAIR_OBJS = probability.o table.o pairDifference.o activity.o \
	discriminationInstance.o siblingUtil.o siblingUtilGenerator.o \
	quiescenceGenerator.o captureAnnotations.o
CATEGORY_OBJS = standardMoveGenerator.o fWMoveGen.o takeBack.o check.o \
	capture.o escape.o promote.o addEffect.o ptypePosition.o \
	probOfEachCategory.o mate.o defense.o probTable.o kingEscape.o \
	pawn.o silver.o fullWidth.o
STAT_OBJS = histogram.o diagonalPreconditioner.o  iterativeLinearSolver.o \
	preconditioner.o matrixMultiplier.o sparseRegressionMultiplier.o \
	twoDimensionalStatistics.o

EXPERIMENTAL_OBJS = rotBitmapEffect.o xmmEffect.o effect.o 

SRCS = $(patsubst %.o,%.cc,$(OBJS))

-include $(patsubst %.cc,.deps/%.d,$(SRCS))

phony-mkdir:
	-mkdir effect_action move_generator effecrecord search checkmate category stat ppair > /dev/null 2>&1 
libosl.a : $(OBJS)
	-rm $@
	$(ARC) $@ $(OBJS)
	-$(RANLIB) $@

clean: 
	-rm -f core *.o $(OBJS) $(PROGNAME) nohup.out
	-rm -rf .deps
distclean: clean 
	rm -f *~

