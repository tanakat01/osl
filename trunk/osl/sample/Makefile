OSL_HOME = ..
include $(OSL_HOME)/makefile.conf
-include $(OSL_HOME)/makefile.local
-include makefile.local

# type make RELEASE=yes to build optimized programs
# type make DEBUG=yes to build programs for debugging

LDFLAGS =  -L$(OSL_LIB_DIR)
LOADLIBES = -losl -lm 

ifeq ($(CXX),icc)
INCLUDES += -I/usr/local/include
OTHERFLAGS = -w1
ifndef RELEASE
CXXOPTFLAGS = -O
OTHERFLAGS +=  -DDEBUG
else
CXXOPTFLAGS = -O3
OTHERFLAGS += -wp_ipo -ipo_obj -unroll8 -DNDEBUG
#PROF = -prof_use
endif
LDFLAGS +=  -L/opt/intel/compiler70/ia32/lib
else
OTHERFLAGS = -pipe -Wall -march=$(CPUTYPE)
ifdef PROFILE
PROF = -g -pg
endif
ifdef DEBUG
CXXOPTFLAGS = -O0
OTHERFLAGS += -g -DDEBUG
else
CXXOPTFLAGS = -O2 
OTHERFLAGS += -frename-registers -funroll-loops -Winline -finline-limit=12000
ifndef PROF
OTHERFLAGS += -fomit-frame-pointer
endif
ifdef RELEASE
OTHERFLAGS += -DNDEBUG
endif
endif
LDFLAGS +=  -L$(CXX_HOME)/lib -Wl,-rpath,$(CXX_HOME)/lib
endif

LDFLAGS += $(PROF)

CXXFLAGS =  -DJOSEKIFILE=\"`pwd`/joseki.dat\"  \
	$(PROF) $(OTHERFLAGS) $(CXXOPTFLAGS) $(INCLUDES) $(ADDITIONALFLAGS)

SRCS = sente.cc getRpData.cc getPiecePairData.cc getCheckProblems.cc \
	caseBasedPlay.cc checkMovePerf.cc checkHashPerf.cc testCategories.cc \
	kisenCheckMate.cc extractStates.cc generatorPerf.cc

PROGRAMS= sente getRpData getPiecePairData getCheckProblems testCategories \
	extractStates kisenCheckMate generatorPerf
$(PROGRAMS): $(OSL_LIB_DIR)/libosl.a 
CC = $(CXX)

# CC, LDFLAGS, LOADLIBES を定義しておくと
# %.o から % を勝手に作ってくれるので
# 特別なもの以外は書く必要がない

all: $(PROGRAMS)

sente : sente.o config.o $(OSL_LIB_DIR)/libosl.a 
	$(CXX) $(LDFLAGS) -o $@ sente.o config.o $(LOADLIBES) 

simpleMovePerf : simpleMovePerf.o
	$(CXX) $(LDFLAGS) -o $@ simpleMovePerf.o $(LOADLIBES) 

clean: 
	rm -f core *.o $(PROGNAME) nohup.out *~
distclean: clean 
	rm -f *~

### data
check1024.txt:
	./kisenCheckMate -S 30 -l 1024 -o $@


-include $(patsubst %.cc,.deps/%.d,$(SRCS))
