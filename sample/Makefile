# Makefile.mf

CXX      = g++
GXX	 = g++
# CXX = icc
#
# type make RELEASE=yes to build optimized programs
ifdef RELEASE
OSL_LIB_DIR=../release
else
DEBUG = true
OSL_LIB_DIR=../lib
endif

OSL_ADD_INCLUDE_DIR=../include
OSL_INCLUDE_DIR=$(OSL_ADD_INCLUDE_DIR)/osl
INCLUDES = -I$(OSL_ADD_INCLUDE_DIR)

# INCLUDES =  -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/
L_FLAGS =  -L$(OSL_LIB_DIR)
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl
L_POSTFLAGS = -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O  -DDEBUG
else
PROF = -w1 -O3 -wp_ipo -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler70/ia32/lib
else
ifdef DEBUG
CXXOPTFLAGS = -O
PROF = -pipe -Wall $(CXXOPTFLAGS) -g -DDEBUG
else
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops 
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=athlon -fomit-frame-pointer -finline-limit=2000 -DNDEBUG
# PROF = -Wall  -O6 -march=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall  -O3 -finline-limit=9600 -DNDEBUG
endif
L_FLAGS +=  -L/usr/local/lib -Wl,-rpath,/usr/local/lib
endif

CXXFLAGS =   -DJOSEKIFILE=\"`pwd`/joseki.dat\" $(PROF) $(INCLUDES)

SRCS = sente.cc getRpData.cc getPiecePairData.cc

all: sente getRpData getPiecePairData

evalPiece : evalPiece.o
	$(CXX) $(L_FLAGS) -o evalPiece evalPiece.o $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 

kisenRead : kisenRead.o
	$(CXX) $(L_FLAGS) -o $@ kisenRead.o $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 

sente : sente.o config.o
	$(CXX) $(L_FLAGS) -o $@ sente.o config.o $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 

getRpData : getRpData.o
	$(CXX) $(L_FLAGS) -o $@ getRpData.o $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 
getPiecePairData : getPiecePairData.o $(OSL_LIB_DIR)/libosl.a 
	$(CXX) $(L_FLAGS) -o $@ $< $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 

simpleMovePerf : simpleMovePerf.o  $(OSL_LIB_DIR)/libosl.a 
	$(CXX) $(L_FLAGS) -o $@ $< $(L_POSTFLAGS) $(OSL_LIB_DIR)/libosl.a 

clean: 
	rm -f core *.o $(PROGNAME) nohup.out *~
distclean: clean 
	rm -f *~

.deps/%.d: %.cc
	mkdir .deps > /dev/null 2>&1; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/\($$*\)\.o[ :]*/\1.o $(subst /,\/,$@) : /g' > $@; \
		  [ -s $@ ] || rm -f $@
-include $(patsubst %.cc,.deps/%.d,$(SRCS))
