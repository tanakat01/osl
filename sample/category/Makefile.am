pkglib_PROGRAMS = generate generatorstat make_move
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = -I$(top_srcdir)/include $(CUSTOM_FLAGS) 											

generate_SOURCES      = generate.cc
generatorstat_SOURCES = generatorstat.cc
make_move_SOURCES     = make_move.cc


