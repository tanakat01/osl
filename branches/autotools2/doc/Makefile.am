htmldir = $(datadir)/doc/$(PACKAGE)

EXTRA_DIST = $(srcdir)/html
# TODO How to install document files.
#html_DATA  = $(EXTRA_DIST)

.PHONY: doxygen
# An original rule. This is not automatically revoked.
doxygen:
	doxygen

# A hook of automake
clean-local:
	-rm -f  $(distdir)/doxygen.err
	-rm -rf $(distdir)/html
	-rm -rf $(distdir)/latex

