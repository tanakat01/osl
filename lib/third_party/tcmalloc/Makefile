OSL_HOME = ../../..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

# type (cd osl/release; make) to build optimized library
ifdef RELEASE
else
DEBUG=t
endif

ifeq ($(CXX),icc)
ifdef DEBUG
CXXOPTFLAGS ?= -O -DCHECKMATE_DEBUG
OTHERFLAGS = -w1 -DDEBUG
else
CXXOPTFLAGS ?= -O3 -ipo_c -ipo_obj -unroll8
OTHERFLAGS =  -w1 -DNDEBUG
endif
else
## gcc
WARNING_FLAGS += -Wall -Wwrite-strings -Werror
#WARNING_FLAGS += -Wall -W -Werror
# -W はまだ大量の警告が出る
OTHERFLAGS = -pipe $(WARNING_FLAGS) $(DEBUGFLAGS) $(CPUOPTION)
ifdef DEBUG
CXXOPTFLAGS ?= -O0 -DDEBUG  -DCHECKMATE_DEBUG
else
CXXOPTFLAGS = -Winline $(RELEASE_CXX_OPTFLAGS) -DNDEBUG
ifndef PROF
CXXOPTFLAGS += -fomit-frame-pointer
endif
OTHERFLAGS +=  -Winline
endif
endif

INCLUDES += -I.
CXXFLAGS = -DOSL_HOME=\"$(shell dirname `pwd`)\" $(CXXOPTFLAGS) $(OTHERFLAGS) \
	$(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : update-headers
	$(MAKE) libtcmalloc.a

OBJS = 	\
	internal_logging.cc  malloc_hook.cc   tcmalloc.cc \
	malloc_extension.cc  system-alloc.cc

SRCS = $(patsubst %.o,%.cc,$(OBJS))
DEPS = $(patsubst %.cc,.deps/%.cc.d,$(SRCS))
ifeq ($(USE_GCH),yes)
HEADER_DEPS = $(patsubst %,.deps/%.d,$(HEADERS))
endif

-include $(DEPS) $(HEADER_DEPS)

libtcmalloc.a : $(OBJS)
	-mkdir .objs
	(cd .objs; for o in $(OBJS); do \
	  target=`echo $$o|sed -e 's/\//-/g'`; \
	  if [ ! -f $$target ]; then \
	    ln -s ../$$o $$target; \
	  fi; \
	done)
	$(ARC) $@ $(patsubst %,.objs/%,$(subst /,-,$(OBJS)))
	-$(RANLIB) $@

### 今まであったファイルが消えた時に必要 (ファイル名の変更など)
light-clean:
	-rm -rf .deps .objs .gch 
	-rm -f libosl.a
### バイナリ互換性がなくなった時に必要 (gcc のバージョンアップなど)
clean: light-clean
	-rm $(OBJS)
distclean: clean 
	rm -f *~

ifeq ($(USE_GCH),yes)
update-headers: $(patsubst %,.gch/%.gch,$(HEADERS))
else
update-headers: 
endif
