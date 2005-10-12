OSL_HOME = ..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

# type make RELEASE=yes to build optimized programs
# type make DEBUG=yes to build programs for debugging

LDFLAGS +=  -L$(OSL_LIB_DIR)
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
OTHERFLAGS = -pipe -Wall $(CPUOPTION)
ifdef PROFILE
PROF = -g -pg
endif
ifdef DEBUG
CXXOPTFLAGS ?= -O0
OTHERFLAGS += -g -DDEBUG
else
CXXOPTFLAGS = $(RELEASE_CXX_OPTFLAGS)
ifndef PROF
OTHERFLAGS += -fomit-frame-pointer
endif
ifdef RELEASE
OTHERFLAGS += -DNDEBUG
endif
endif
ifdef MACOSX
LDFLAGS +=  -L$(CXX_HOME)/lib
else
LDFLAGS +=  -L$(CXX_HOME)/lib -Wl,-rpath,$(CXX_HOME)/lib
endif
endif

LDFLAGS += $(PROF)

CXXFLAGS =  -DOSL_HOME=\"$(shell dirname `pwd`)\" $(PROF) $(OTHERFLAGS) $(CXXOPTFLAGS) \
	$(GCH_INCLUDES) $(INCLUDES) $(ADDITIONALFLAGS)

PERFORMANCE_SRCS = generatorPerf.cc checkHashPerf.cc isCheckPerf.cc pin_perf.cc
# commented out because their compilation take very long time: checkMovePerf.cc simpleMovePerf.cc fixedDepthSearchPerf.cc
EVAL_SRCS = show-state.cc
PPAIR_SRCS = pairdiff.cc pairedit.cc pairstat.cc 
DEBUG_SRCS = printPdp.cc printPosition.cc printMove.cc printPiece.cc \
	printPtypeO.cc
OPENING_SRCS = convert.cc showOpening.cc opening-validator.cc
CATEGORY_SRCS = generatorstat.cc make_move.cc generate.cc
RECORD_SRCS = check-kisen.cc
SRCS = 	checkstat.cc fixed-checkmate.cc random_play.cc legal_moves.cc \
	showRecord.cc showOpening.cc convent.cc show_repetition.cc \
	progress/show-state.cc \
	quiescence/quiescencestat.cc quiescence/range-vs-nodes.cc \
	$(patsubst %.cc,category/%.cc,$(CATEGORY_SRCS)) \
	$(patsubst %.cc,performance/%.cc,$(PERFORMANCE_SRCS)) \
	$(patsubst %.cc,eval/%.cc,$(EVAL_SRCS)) \
	$(patsubst %.cc,eval/ppair/%.cc,$(PPAIR_SRCS)) \
	$(patsubst %.cc,debug/%.cc,$(DEBUG_SRCS)) \
	$(patsubst %.cc,opening/%.cc,$(OPENING_SRCS)) \
	$(patsubst %.cc,record/%.cc,$(RECORD_SRCS))


PROGRAMS = $(SRCS:.cc=) 
CC = $(CXX)

# CC, LDFLAGS, LOADLIBES を定義しておくと
# %.o から % を勝手に作ってくれるので
# 特別なもの以外は書く必要がない

all: $(PROGRAMS)
$(PROGRAMS): $(OSL_LIB_DIR)/libosl.a 

opening/convert: opening/convert.o opening/openingBookConverter.o
opening/openingBookConverter.o: opening/openingBookConverter.cc opening/openingBookConverter.h

clean: 
	rm -f core *.o $(PROGNAME) nohup.out *~
distclean: clean 
	rm -f *~

-include $(patsubst %.cc,.deps/%.cc.d,$(SRCS))
