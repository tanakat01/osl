# Makefile.mf
 ARC = ar rc
 RANLIB = ranlib

 OSL_ADD_INCLUDE_DIR=../include
 OSL_INCLUDE_DIR=$(OSL_ADD_INCLUDE_DIR)/osl
 CXX      = g++
# CXX = icc
#
# DEBUG = true


INCLUDES = -I$(OSL_ADD_INCLUDE_DIR)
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
PROF = -Wall -Wno-non-template-friend -O6 -mcpu=athlon -fomit-frame-pointer -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O6 -mcpu=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS =  -L/usr/local/lib
endif

CXXFLAGS =  $(PROF) $(INCLUDES)

all : libosl.a

O_FILES = ptype.o player.o board.o piece.o state.o record.o csa.o move.o direction.o makeAllMoves.o doAllMoves.o doAddEffectMoves.o effect.o effectPass.o numBitmapEffect.o rotBitmapEffect.o xmmEffect.o hash.o

ptype.o : $(OSL_INCLUDE_DIR)/ptype.h

direction.o : $(OSL_INCLUDE_DIR)/direction.h

player.o : $(OSL_INCLUDE_DIR)/player.h

board.o : $(OSL_INCLUDE_DIR)/board.h

piece.o : $(OSL_INCLUDE_DIR)/piece.h

state.o : $(OSL_INCLUDE_DIR)/board.h $(OSL_INCLUDE_DIR)/ptype.h $(OSL_INCLUDE_DIR)/piece.h $(OSL_INCLUDE_DIR)/state.h

record.o : $(OSL_INCLUDE_DIR)/record.h $(OSL_INCLUDE_DIR)/move.h $(OSL_INCLUDE_DIR)/state.h $(OSL_INCLUDE_DIR)/player.h 

makeAllMoves.o : $(OSL_INCLUDE_DIR)/makeAllMoves.h $(OSL_INCLUDE_DIR)/state.h

doAllMoves.o : $(OSL_INCLUDE_DIR)/doAllMoves.h $(OSL_INCLUDE_DIR)/state.h

doAddEffectMoves.o : $(OSL_INCLUDE_DIR)/doAddEffectMoves.h $(OSL_INCLUDE_DIR)/state.h

effect.o : $(OSL_INCLUDE_DIR)/effect.h $(OSL_INCLUDE_DIR)/rotEagerEffect.h

numBitmapEffect.o : $(OSL_INCLUDE_DIR)/effect.h $(OSL_INCLUDE_DIR)/effectPass.h $(OSL_INCLUDE_DIR)/numBitmapEffect.h

rotBitmapEffect.o : $(OSL_INCLUDE_DIR)/effect.h $(OSL_INCLUDE_DIR)/effectPass.h $(OSL_INCLUDE_DIR)/rotBitmapEffect.h

xmmEffect.o : $(OSL_INCLUDE_DIR)/effect.h $(OSL_INCLUDE_DIR)/effectPass.h $(OSL_INCLUDE_DIR)/xmmEffect.h

effectPass.o : $(OSL_INCLUDE_DIR)/effectPass.h


csa.o : $(OSL_INCLUDE_DIR)/csa.h $(OSL_INCLUDE_DIR)/record.h

hash.o : $(OSL_INCLUDE_DIR)/hash.h 

libosl.a : $(O_FILES)
	$(ARC) libosl.a $(O_FILES)
	-$(RANLIB) libosl.a


clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
