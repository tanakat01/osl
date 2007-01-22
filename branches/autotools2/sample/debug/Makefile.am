pkglib_PROGRAMS = printPdp printPosition printMove printPiece printPtypeO 
LDADD = $(top_builddir)/lib/libosl.la $(top_builddir)/lib/libosl_tcmalloc.la \
	$(BOOST_LDFLAGS) $(BOOST_FILESYSTEM_LIB) $(BOOST_THREAD_LIB)
AM_CXXFLAGS = $(BOOST_CPPFLAGS) -I$(top_srcdir)/include $(CUSTOM_FLAGS)											

printPdp_SOURCES      = printPdp.cc
printPosition_SOURCES = printPosition.cc
printMove_SOURCES     = printMove.cc
printPiece_SOURCES    = printPiece.cc
printPtypeO_SOURCES   = printPtypeO.cc


