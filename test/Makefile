# Makefile.mf

 CXX      = g++
# CXX = icc
#
# DEBUG = true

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
PROF = -w1 -O3 -wp_ipo -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler60/ia32/lib
else
ifdef DEBUG
PROF = -Wall -Wno-non-template-friend -O0 -g -DDEBUG
else
PROF = -Wall -Wno-non-template-friend -O6 -mcpu=athlon -fomit-frame-pointer -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O6 -mcpu=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS +=  -L/usr/local/lib
endif

CXXFLAGS =  $(PROF) $(INCLUDES)

all : mytest

O_FILES = mytest.o boardTest.o ptypeTest.o playerTest.o pieceTest.o stateTest.o recordTest.o csaTest.o tmpTest.o directionTest.o makeAllMovesTest.o doAllMovesTest.o doAddEffectMovesTest.o effectTest.o hashTest.o

mytest.o : boardTest.h ptypeTest.h playerTest.h pieceTest.h stateTest.h recordTest.h csaTest.h tmpTest.h effectTest.h hashTest.h

boardTest.o : boardTest.h $(OSL_INCLUDE_DIR)/board.h

ptypeTest.o : ptypeTest.h $(OSL_INCLUDE_DIR)/ptype.h

directionTest.o : directionTest.h $(OSL_INCLUDE_DIR)/direction.h

playerTest.o : playerTest.h $(OSL_INCLUDE_DIR)/player.h

pieceTest.o : pieceTest.h $(OSL_INCLUDE_DIR)/piece.h

stateTest.o : stateTest.h $(OSL_INCLUDE_DIR)/state.h $(OSL_INCLUDE_DIR)/board.h $(OSL_INCLUDE_DIR)/ptype.h 

recordTest.o : recordTest.h $(OSL_INCLUDE_DIR)/record.h $(OSL_INCLUDE_DIR)/move.h

tmpTest.o : tmpTest.h $(OSL_INCLUDE_DIR)/csa.h $(OSL_INCLUDE_DIR)/record.h $(OSL_INCLUDE_DIR)/state.h $(OSL_INCLUDE_DIR)/perfmon.h 

makeAllMovesTest.o : makeAllMovesTest.h $(OSL_INCLUDE_DIR)/makeAllMoves.h $(OSL_INCLUDE_DIR)/state.h

doAllMovesTest.o : doAllMovesTest.h $(OSL_INCLUDE_DIR)/doAllMoves.h $(OSL_INCLUDE_DIR)/state.h

doAddEffectMovesTest.o : doAddEffectMovesTest.h $(OSL_INCLUDE_DIR)/doAddEffectMoves.h $(OSL_INCLUDE_DIR)/state.h

effectTest.o : effectTest.h $(OSL_INCLUDE_DIR)/effect.h $(OSL_INCLUDE_DIR)/rotEagerEffect.h

hashTest.o : hashTest.h $(OSL_INCLUDE_DIR)/hash.h

$(OSL_LIB_DIR)/libosl.a :
	+cd $(OSL_LIB_DIR) ; make

mytest: $(O_FILES) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(L_FLAGS) -o mytest $(O_FILES) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit

#	$(CXX) $(L_FLAGS) -o mytest $(O_FILES) $(L_POSTFLAGS) -losl -lcppunit



clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
