htmldir = $(datadir)/doc/$(PACKAGE)

EXTRA_DIST = html
html_DATA  = html

.PHONY: doxygen
# An original rule. This is not automatically revoked.
doxygen:
	doxygen

# A hook of automake
clean-local:
	-rm -f  $(distdir)/doxygen.err
	-rm -rf $(distdir)/html
	-rm -rf $(distdir)/latex

