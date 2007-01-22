pkglib_PROGRAMS = quiescencestat range-vs-nodes
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS)											

quiescencestat_SOURCES = quiescencestat.cc
range_vs_nodes_SOURCES = range-vs-nodes.cc

