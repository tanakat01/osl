# Makefile.mf

#  CXX      = g++
 CXX = icc
#
 DEBUG = true


INCLUDES =  -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/
L_FLAGS =  -L/usr/X11R6/lib
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl
L_POSTFLAGS = -lm 

ifeq ($(CXX),icc)
ifdef DEBUG
PROF = -w1 -O0  -DDEBUG
else
PROF = -w1 -O3 -Qoption,c,-ip_ninl_max_total_stats=1000 -Qoption,c,-ip_ninl_min_stats=100 -wp_ipo -ipo_obj -unroll8 -DNDEBUG -prof_use
endif
L_FLAGS +=  -L/opt/intel/compiler60/ia32/lib
else
ifdef DEBUG
PROF = -Wall -O0 -g -DDEBUG
else
PROF = -Wall -O2 -g -DNDEBUG
endif
L_FLAGS =  -L/usr/local/lib
endif

CXXFLAGS =  $(PROF) $(INCLUDES)

all : mytest

TEST_O_FILES = mytest.o boardTest.o ptypeTest.o ptype.o playerTest.o player.o board.o piece.o pieceTest.o state.o stateTest.o record.o recordTest.o csa.o csaTest.o move.o tmpTest.o direction.o directionTest.o

mytest.o : boardTest.h ptypeTest.h playerTest.h pieceTest.h stateTest.h recordTest.h csaTest.h tmpTest.h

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

csa.o : csa.h record.h

mytest: $(TEST_O_FILES)
	$(CXX) $(L_FLAGS) -o mytest $(TEST_O_FILES) $(L_POSTFLAGS) -lcppunit


analyze: $(ANALYZE_O_FILES)
	$(CXX) $(L_FLAGS) -o analyze $(ANALYZE_O_FILES) $(L_POSTFLAGS)

categorize: $(CATEGORIZE_O_FILES)
	$(CXX) $(L_FLAGS) -o categorize $(CATEGORIZE_O_FILES) $(L_POSTFLAGS)

checktest: $(CHECKTEST_O_FILES)
	$(CXX) $(L_FLAGS) -o checktest $(CHECKTEST_O_FILES) $(L_POSTFLAGS)

.c.o: 
	$(CC) -c $(C_FLAGS) $<

clean: 
	rm -f core *.o $(PROGNAME) nohup.out
distclean: clean 
	rm -f *~
