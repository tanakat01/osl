pkglib_PROGRAMS = pairdiff pairedit pairstat
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS)											

pairdiff_SOURCES = pairdiff.cc
pairedit_SOURCES = pairedit.cc
pairstat_SOURCES = pairstat.cc


