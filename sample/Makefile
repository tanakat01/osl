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

LDFLAGS =  -L$(OSL_LIB_DIR)
LOADLIBES = $(OSL_LIB_DIR)/libosl.a -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O  -DDEBUG
else
PROF = -w1 -O3 -wp_ipo -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
LDFLAGS +=  -L/opt/intel/compiler70/ia32/lib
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
LDFLAGS +=  -L/usr/local/lib -Wl,-rpath,/usr/local/lib
endif

CXXFLAGS =   -DJOSEKIFILE=\"`pwd`/joseki.dat\" $(PROF) $(INCLUDES)

SRCS = sente.cc getRpData.cc getPiecePairData.cc getCheckProblems.cc \
	caseBasedPlay.cc checkMovePerf.cc checkHashPerf.cc testCategories.cc \
	kisenCheckMate.cc extractStates.cc

all: sente getRpData getPiecePairData getCheckProblems testCategories \
	extractStates

CC = $(CXX)

# CC, LDFLAGS, LOADLIBES を定義しておくと
# %.o から % を勝手に作ってくれるので
# 特別なもの以外は書く必要がない

sente : sente.o config.o $(OSL_LIB_DIR)/libosl.a 
	$(CXX) $(LDFLAGS) -o $@ sente.o config.o $(LOADLIBES) 

clean: 
	rm -f core *.o $(PROGNAME) nohup.out *~
distclean: clean 
	rm -f *~

.deps/%.d: %.cc
	if [ ! -d .deps ]; then mkdir .deps; fi; \
	set -e; $(GXX) -MM $(CXXFLAGS) $< \
		| sed 's/\($$*\)\.o[ :]*/\1.o $(subst /,\/,$@) : /g' > $@; \
		  [ -r $@ ] || rm -f $@
-include $(patsubst %.cc,.deps/%.d,$(SRCS))
