OSL_HOME = ..
-include $(OSL_HOME)/makefile.local
-include makefile.local
include $(OSL_HOME)/makefile.conf

# type make RELEASE=yes to build optimized programs
# type make DEBUG=yes to build programs for debugging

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
ifdef DEBUG
CXXOPTFLAGS = -O0
PROF = -pipe -Wall $(CXXOPTFLAGS) -g -DDEBUG
else
<<<<<<< Makefile
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops 
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=athlon -fomit-frame-pointer -finline-limit=4000 -DNDEBUG
# PROF = -Wall  -O6 -march=athlon -fomit-frame-pointer -freg-struct-return -finline-limit=600 -DNDEBUG
# PROF = -Wall  -O3 -finline-limit=9600 -DNDEBUG
=======
CXXOPTFLAGS = -O2 -frename-registers -funroll-loops -Winline
PROF = -pipe -Wall $(CXXOPTFLAGS) -march=$(CPUTYPE) -fomit-frame-pointer -finline-limit=8000
ifdef RELEASE
PROF += -DNDEBUG
>>>>>>> 1.36
endif
endif
LDFLAGS +=  -L$(CXX_HOME)/lib -Wl,-rpath,$(CXX_HOME)/lib
endif

CXXFLAGS =   -DJOSEKIFILE=\"`pwd`/joseki.dat\" $(PROF) $(INCLUDES)

SRCS = sente.cc getRpData.cc getPiecePairData.cc getCheckProblems.cc \
	caseBasedPlay.cc checkMovePerf.cc checkHashPerf.cc testCategories.cc \
	kisenCheckMate.cc extractStates.cc

PROGRAMS= sente getRpData getPiecePairData getCheckProblems testCategories \
	extractStates kisenCheckMate
$(PROGRAMS): $(OSL_LIB_DIR)/libosl.a 
CC = $(CXX)

# CC, LDFLAGS, LOADLIBES を定義しておくと
# %.o から % を勝手に作ってくれるので
# 特別なもの以外は書く必要がない

all: $(PROGRAMS)

sente : sente.o config.o $(OSL_LIB_DIR)/libosl.a 
	$(CXX) $(LDFLAGS) -o $@ sente.o config.o $(LOADLIBES) 

clean: 
	rm -f core *.o $(PROGNAME) nohup.out *~
distclean: clean 
	rm -f *~

### data
check1024.txt:
	./kisenCheckMate -S 30 -l 1024 -o $@


-include $(patsubst %.cc,.deps/%.d,$(SRCS))
