# Makefile.mf
 ARC = ar rc
 RANLIB = ranlib

 OSL_ADD_INCLUDE_DIR=../include
 OSL_INCLUDE_DIR=$(OSL_ADD_INCLUDE_DIR)/osl
CXX      = g++
# CXX = icc
#
# type (cd osl/release; make) build optimized library
ifdef RELEASE
else
DEBUG = true
endif

INCLUDES = -I$(OSL_ADD_INCLUDE_DIR)
# INCLUDES =  -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/
L_FLAGS =  -L/usr/X11R6/lib
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl
L_POSTFLAGS = -lm 

ifeq ($(CXX),icc)
INCLUDES += -I/usr/local/include
ifdef DEBUG
CXXOPTFLAGS = -O
PROF = -w1 $(CXXOPTFLAGS)  -DDEBUG
else
CXXOPTFLAGS = -O3
PROF = -w1 $(CXXOPTFLAGS) -ipo_c -ipo_obj -unroll8 -DNDEBUG #-wp_ipo -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler70/ia32/lib
else
ifdef DEBUG
CXXOPTFLAGS = -O0
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=athlon -g -DDEBUG # -Wno-non-template-friend
else
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops 
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=athlon -fomit-frame-pointer -finline-limit=2000 -DNDEBUG
#-finline-limit=600
# PROF = -Wall -Wno-non-template-friend -O6 -march=athlon -fomit-frame-pointer -freg-struct-return -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS =  -L/usr/local/lib
endif

ifdef PROFILE
PROF = -Wall -Wno-non-template-friend -O6 -march=athlon -finline-limit=600 -DNDEBUG -pg
endif
CXXFLAGS =  $(PROF) $(INCLUDES)

all : libosl.a

OBJS = 	generateAllMoves.o generateAddEffectMoves.o generateEscapeMoves.o generateCaptureMoves.o \
	ptype.o position.o player.o board.o bitXmask.o piece.o record.o csa.o csaString.o move.o direction.o  \
	effect.o effectPass.o numBitmapEffect.o kanjiPrint.o moveSorter.o \
	rotBitmapEffect.o xmmEffect.o hash.o openingBook.o pieceEval.o progress.o \
	moveLogProb.o mtdfRecorder.o bitSimpleState.o evalHashEffectState.o \
	simpleHashTable.o kisen.o fullWidth.o  kingEscapeMoves.o \
	captureCheckMoveGen.o numEffectState.o hashEffectState.o \
	moveVector.o moveLogProbVector.o \
	piecePairEval.o pairEvalHashEffectState.o \
	simpleCheckHashTable.o soma.o compositEvalHashEffectState.o\
	limitToCheckCount.o checkmateSearcher.o \
	captureEscapeMoveGen.o otherMoveGen.o tableAnalyzer.o  \
	boardEffectState.o doUndoMoveLock.o
SRCS = $(patsubst %.o,%.cc,$(OBJS))

# by kaneko@graco.c.u-tokyo.ac.jp
# 2002/12/11
GXX=g++

.deps/%.d: %.cc
	mkdir .deps > /dev/null 2>&1; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/\($$*\)\.o[ :]*/\1.o $(subst /,\/,$@) : /g' > $@; \
		  [ -s $@ ] || rm -f $@

-include $(patsubst %.cc,.deps/%.d,$(SRCS))

libosl.a : $(OBJS)
	-rm $@
	$(ARC) libosl.a $(OBJS)
	-$(RANLIB) libosl.a


clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~

