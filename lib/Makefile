# Makefile.mf

# CXX = icc
#  PROF = -O3  -wp_ipo -ipo_obj -unroll8 -I/opt/intel/compiler50/ia32/include/  # -prof_use
#  PROF = -O  -I/opt/intel/compiler50/ia32/include/  # -prof_use
# PROF = -O0 -g -I/opt/intel/compiler50/ia32/include/
# PROF = -p -O3 -axiM -xiM -wp_ipo -ipo_obj -unroll8
  CXX      = g++
#  PROF    =  -Wall -O2
 PROF    = -Wall -g -DDEBUG
C_FLAGS =  $(PROF) -L/usr/local/include -I. -I/usr/local/include -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/ # -DDEBUG
CXXFLAGS =  $(PROF) -L/usr/local/include  -I. -I/usr/local/include -I/usr/local/lib/glib/include -I/usr/lib/glib/include -I/usr/include/gtk-1.2/ -I/usr/include/glib-1.2/ # -DDEBUG
# L_FLAGS =  $(PROF) -L/usr/X11R6/lib -L/usr/local/lib -L/usr/local/lib/glib/include -L/usr/lib/glib/include 
L_FLAGS =  $(PROF) -L/usr/X11R6/lib -L/opt/intel/comipler50/ia32/lib -L/usr/local/lib/glib/include -L/usr/lib/glib/include 
# L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl -lcprts
L_POSTFLAGS = -lpthread -lgtk -lgdk -lglib -lXext -lX11 -lm -lgmodule -ldl

PROGNAME = mytest

LIB_O_FILES = csa.o board.o record.o err.o  move.o time.o  hash.o effect.o move_gen.o check.o

CATEGORIZE_O_FILES = categorize.o  $(LIB_O_FILES)
ANALYZE_O_FILES = analyze.o  $(LIB_O_FILES)
CHECKTEST_O_FILES = checktest.o  $(LIB_O_FILES)

O_FILES = shogi.o csa.o board.o file_dialogue.o promote_dialogue.o communication.o record.o start_dialogue.o comm_dialogue.o comp_move.o transposition.o err.o  move.o move_gen.o time.o ids.o eval.o effect.o


HEADERS = shogi.h board.h piece.h move.h effect.h comp.h record.h csa.h comm.h err.h proto.h transposition.h eval.h

all : mytest

$(O_FILES) : $(HEADERS)

TEST_O_FILES = mytest.o boardTest.o ptypeTest.o ptype.o playerTest.o player.o board.o piece.o pieceTest.o state.o stateTest.o

mytest.o : boardTest.h ptypeTest.h playerTest.h pieceTest.h stateTest.h

boardTest.o : boardTest.h board.h

ptypeTest.o : ptypeTest.h ptype.h

playerTest.o : playerTest.h player.h

player.o : player.h

board.o : board.h

piece.o : piece.h

pieceTest.o : pieceTest.h piece.h

state.o : state.h

state.h : board.h ptype.h piece.h

stateTest.o : stateTest.h state.h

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
