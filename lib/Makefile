# Makefile.mf

 CXX = icc
#  PROF = -DNDEBUG -O3  -wp_ipo -ipo_obj -unroll8 -I/opt/intel/compiler60/ia32/include/  # -prof_use
  PROF = -w1 -DNDEBUG -O3  -I/opt/intel/compiler60/ia32/include/  # -prof_use
# PROF = -O0 -g -I/opt/intel/compiler50/ia32/include/
# PROF = -p -O3 -axiM -xiM -wp_ipo -ipo_obj -unroll8
  CXX      = g++
 PROF    =  -DNDEBUG -Wall -O2
# PROF    = -Wall -g -DDEBUG
C_FLAGS =  $(PROF) -I. -I/usr/local/include -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/ # -DDEBUG
CXXFLAGS =  $(PROF)  -I/usr/local/include -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/ # -DDEBUG
 L_FLAGS =  $(PROF) -L/usr/X11R6/lib -L/usr/local/lib -L/usr/local/lib/glib/include -L/usr/lib/glib/include 
#L_FLAGS =  $(PROF) -L/usr/X11R6/lib -L/opt/intel/compiler60/ia32/lib -L/usr/local/lib/glib/include -L/usr/lib/glib/include 
#L_FLAGS =  $(PROF) -L/usr/X11R6/lib -L/usr/local/lib -L/opt/intel/compiler60/ia32/lib -L/usr/local/lib/glib/include -L/usr/lib/glib/include 
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl -lcprts
L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl

all : mytest

TEST_O_FILES = mytest.o boardTest.o ptypeTest.o ptype.o playerTest.o player.o board.o piece.o pieceTest.o state.o stateTest.o record.o recordTest.o csa.o csaTest.o

mytest.o : boardTest.h ptypeTest.h playerTest.h pieceTest.h stateTest.h recordTest.h csaTest.h

boardTest.o : boardTest.h board.h

ptypeTest.o : ptypeTest.h ptype.h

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
