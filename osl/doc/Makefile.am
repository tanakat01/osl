htmldir = $(datadir)/doc/$(PACKAGE)

EXTRA_DIST = html
html_DATA  = html

html-local: $(nobase_include_HEADERS)
	doxygen

clean-local:
	-rm -f  $(distdir)/doxygen.err
	-rm -rf $(distdir)/html
	-rm -rf $(distdir)/latex

