# Makefile.mf

 CXX      = g++
# CXX = icc
#
 DEBUG = true


# INCLUDES =  -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/
L_FLAGS =  -L/usr/X11R6/lib
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl
L_POSTFLAGS = -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O0  -DDEBUG
else
PROF = -w1 -O3 -wp_ipo -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler60/ia32/lib
else
ifdef DEBUG
PROF = -Wall -Wno-non-template-friend -O0 -g -DDEBUG
else
PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS =  -L/usr/local/lib
endif

CXXFLAGS =  $(PROF) $(INCLUDES)

all : mytest

O_FILES = ptype.o player.o board.o piece.o state.o record.o csa.o move.o direction.o makeAllMoves.o doAllMoves.o doAddEffectMoves.o effect.o

TEST_O_FILES = mytest.o boardTest.o ptypeTest.o playerTest.o pieceTest.o stateTest.o recordTest.o csaTest.o tmpTest.o directionTest.o makeAllMovesTest.o doAllMovesTest.o doAddEffectMovesTest.o effectTest.o

mytest.o : boardTest.h ptypeTest.h playerTest.h pieceTest.h stateTest.h recordTest.h csaTest.h tmpTest.h effectTest.h

ptype.o : ptype.h

direction.o : direction.h

boardTest.o : boardTest.h board.h

ptypeTest.o : ptypeTest.h ptype.h

directionTest.o : directionTest.h direction.h

playerTest.o : playerTest.h player.h

player.o : player.h

board.o : board.h

piece.o : piece.h

pieceTest.o : pieceTest.h piece.h

state.o : board.h ptype.h piece.h state.h

stateTest.o : stateTest.h state.h board.h ptype.h 

recordTest.o : recordTest.h record.h move.h

record.o : record.h move.h state.h player.h 

csaTest.o : csaTest.h csa.h record.h state.h perfmon.h 

tmpTest.o : tmpTest.h csa.h record.h state.h perfmon.h 

makeAllMoves.o : makeAllMoves.h state.h

makeAllMovesTest.o : makeAllMovesTest.h makeAllMoves.h state.h

doAllMoves.o : doAllMoves.h state.h

doAllMovesTest.o : doAllMovesTest.h doAllMoves.h state.h

doAddEffectMoves.o : doAddEffectMoves.h state.h

doAddEffectMovesTest.o : doAddEffectMovesTest.h doAddEffectMoves.h state.h

effect.h : effect.h

effectTest.o : effectTest.h effect.h

csa.o : csa.h record.h

mytest: $(TEST_O_FILES) $(O_FILES)
	$(CXX) $(L_FLAGS) -o mytest $(TEST_O_FILES) $(O_FILES) $(L_POSTFLAGS) -lcppunit




clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
