OSL_HOME = ..
-include $(OSL_HOME)/makefile.local
-include makefile.local
include $(OSL_HOME)/makefile.conf

# type make RELEASE=yes to build optimized programs

LDFLAGS =  -L$(OSL_LIB_DIR)
LOADLIBES = -losl -lm 

ifeq ($(CXX),icc)
ifndef RELEASE
PROF = -w1 -O  -DDEBUG
else
PROF = -w1 -O3 -wp_ipo -ipo_obj -unroll8 -DNDEBUG # -prof_use
endif
LDFLAGS +=  -L/opt/intel/compiler70/ia32/lib
else
ifndef RELEASE
CXXOPTFLAGS = -O
PROF = -pipe -Wall $(CXXOPTFLAGS) -g -DDEBUG
else
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops -Winline
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=$(CPUTYPE) -fomit-frame-pointer -finline-limit=8000 -DNDEBUG
endif
LDFLAGS +=  -L$(CXX_HOME)/lib -Wl,-rpath,$(CXX_HOME)/lib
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

-include $(patsubst %.cc,.deps/%.d,$(SRCS))
