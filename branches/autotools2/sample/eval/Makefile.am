SUBDIRS = . ppair

pkglib_PROGRAMS = show-state
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS) 											

show_state_SOURCES = show-state.cc

