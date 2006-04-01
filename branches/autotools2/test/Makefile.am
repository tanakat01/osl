SUBDIRS = category checkmate container effect effect_util enter_king \
					eval game_playing hash misc move_action move_classifier \
					move_generator move_order ntesuki progress record \
					search state threatmate .

include test.am

noinst_LTLIBRARIES    += libtestAll.la libtestOne.la
libtestAll_la_SOURCES = testAll.cc
libtestAll_CXXFLAGS   = $(AM_CXXFLAGS)
libtestOne_la_SOURCES = testOne.cc
libtestOne_CXXFLAGS   = $(AM_CXXFLAGS)


check_PROGRAMS += testAll testSearch testNtesuki \
								 testCategory testOpening
#LDADD = libtest.la $(top_builddir)/lib/libosl.la
#AM_CXXFLAGS = -I$(top_srcdir)/include \
#							-DOSL_HOME=\"@prefix@/share/@PACKAGE@\" \
#							-DOSL_DATADIR=\"@prefix@/share/@PACKAGE@/data/\" \
#							-DCSAFILES=\"@prefix@/share/@PACKAGE@/data/kifdat/\"  											

testAll_SOURCES    = testAll.cc
testAll_LDADD      = libtestAll.la libtest.la $(LDADD)
testAll_CXXFLAGS   = $(AM_CXXFLAGS)

#testLong_LDADD     = libtestOne.la
#testBoard_SOURCES  = testAll.cc
#testBoard_LDADD    = libtestAll.la 

testSearch_SOURCES  = testAll.cc
testSearch_LDADD    = libtestAll.la search/libsearch.la checkmate/libcheckmate.la \
										  game_playing/libgame_playing.la $(LDADD)
testSearch_CXXFLAGS = $(AM_CXXFLAGS)

testNtesuki_SOURCES  = testAll.cc
testNtesuki_LDADD    = libtestAll.la ntesuki/libntesuki.la $(LDADD)
testNtesuki_CXXFLAGS = $(AM_CXXFLAGS)

testCategory_SOURCES  = 
testCategory_LDADD    = libtestAll.la category/libcategory.la $(LDADD)
testCategory_CXXFLAGS = $(AM_CXXFLAGS)

testOpening_SOURCES  = testAll.cc
testOpening_LDADD    = record/opening/libopening.la $(LDADD)
testOpening_CXXFLAGS = $(AM_CXXFLAGS)

