RELEASE = true
vpath %.cc ../lib
vpath %.cc ../lib/ppair

include ../lib/Makefile

all-release: all
	 find ../lib -type d | sed "s/\.\.\/lib\///" | xargs mkdir -p
