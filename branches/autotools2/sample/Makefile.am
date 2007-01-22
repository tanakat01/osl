SUBDIRS = . category performance eval debug opening progress quiescence record

pkglib_PROGRAMS = checkstat fixed-checkmate random_play legal_moves \
				  showRecord show_repetition 
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS)											

checkstat_SOURCES       = checkstat.cc
fixed_checkmate_SOURCES = fixed-checkmate.cc
random_play_SOURCES     = random_play.cc
legal_moves_SOURCES     = legal_moves.cc
showRecord_SOURCES      = showRecord.cc
show_repetition_SOURCES = show_repetition.cc

