pkglib_PROGRAMS = generatorPerf checkHashPerf isCheckPerf pin_perf mtdfPerf \
                  category_perf
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS)											

generatorPerf_SOURCES = generatorPerf.cc
checkHashPerf_SOURCES = checkHashPerf.cc
isCheckPerf_SOURCES   = isCheckPerf.cc
pin_perf_SOURCES      = pin_perf.cc
mtdfPerf_SOURCES      = mtdfPerf.cc
category_perf_SOURCES = category_perf.cc
