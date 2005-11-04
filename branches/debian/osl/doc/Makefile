DOXYGEN ?= doxygen
all:
	doxygen
	find . -name '*.html' -exec perl -pi -e 's/td nowrap/td/g' {} \;
