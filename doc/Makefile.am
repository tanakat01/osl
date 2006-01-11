htmldir = $(datadir)/doc/$(PACKAGE)

EXTRA_DIST = $(srcdir)/html

.PHONY: doxygen
# An original rule. This is not automatically revoked.
doxygen :
	doxygen

# A hook of automake
install-data-local :
	-cp -pPR $(srcdir)/html $(htmldir)

clean-local :
	-rm -f  $(distdir)/doxygen.err
	-rm -rf $(distdir)/html
	-rm -rf $(distdir)/latex

