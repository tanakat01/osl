# Makefile.mf

CXX      = g++
# CXX = icc
#
DEBUG = true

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
PROF = -w1 -O3 -ipo_c -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler70/ia32/lib
INCLUDES += -I /usr/local/include
else
ifdef DEBUG
PROF = -pipe -Wall -Wno-non-template-friend -O -g -DDEBUG -fno-inline -fno-default-inline
else
PROF = -pipe -Wall -Wno-non-template-friend -O6 -march=athlon -fomit-frame-pointer -finline-limit=1200 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O6 -march=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall -Wno-non-template-friend -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS +=  -L/usr/local/lib
endif

ifdef PROFILE
PROF = -Wall -Wno-non-template-friend -O6 -march=athlon -finline-limit=1200 -DNDEBUG -pg
endif
CXXFLAGS =  $(PROF) $(INCLUDES)

all : mytest

OBJS = mytest.o boardTest.o ptypeTest.o playerTest.o pieceTest.o stateTest.o recordTest.o csaTest.o directionTest.o doAllMovesTest.o doAddEffectMovesTest.o effectTest.o hashTest.o evalTest.o mtdfTest.o rpMoveGenTest.o doEscapeMovesTest.o

SRCS = $(patsubst %.o,%.cc,$(OBJS))

# by kaneko@graco.c.u-tokyo.ac.jp
# 2002/12/11

GXX=g++

.deps/%.d: %.cc
	mkdir .deps > /dev/null 2>&1; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/\($$*\)\.o[ :]*/\1.o $(subst /,\/,$@) : /g' > $@; \
		  [ -s $@ ] || rm -f $@

%: %.o
	$(CXX) $(CXXFLAGS) -D_TESTHEADER_=\"$@.h\" -D_TESTCLASS_=$@ -o $@ fileTest.cc $< $(L_FLAGS) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit


-include $(patsubst %.cc,.deps/%.d,$(SRCS))

mytest: $(OBJS) $(OSL_LIB_DIR)/libosl.a
	$(CXX) $(L_FLAGS) -o mytest $(OBJS) $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a -lcppunit

clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
