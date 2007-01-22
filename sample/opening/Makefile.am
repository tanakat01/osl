pkglib_PROGRAMS = convert showOpening opening-validator
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS) 											

convert_SOURCES           = convert.cc openingBookConverter.cc openingBookConverter.h
showOpening_SOURCES       = showOpening.cc
opening_validator_SOURCES = opening-validator.cc

