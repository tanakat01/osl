OSL_HOME = ../../..
-include makefile.local
-include $(OSL_HOME)/makefile.local
include $(OSL_HOME)/makefile.conf

ifndef DEBUG
RELEASE=t
else
endif

ifdef DEBUG
CXXOPTFLAGS ?= -O -DDEBUG 
else
CXXOPTFLAGS = $(RELEASE_CXX_OPTFLAGS) -DNDEBUG
endif

INCLUDES += -I.
DEFINES = -DHAVE_CONFIG_H -D_THREAD_SAFE
# -pthread
# xxx
WARNING_FLAGS += -Wno-sign-compare

CXXFLAGS = $(DEFINES) $(CXXOPTFLAGS) $(OTHERFLAGS) $(CPUOPTION) \
	$(WARNING_FLAGS) $(PROF) $(GCH_INCLUDES) $(INCLUDES)

all : update-headers
	$(MAKE) libtcmalloc.a

OBJS = 	\
  internal_logging.o     maybe_threads.o        tcmalloc.o \
  malloc_extension.o     system-alloc.o  malloc_hook.o \
  stacktrace.o \
  base/logging.o base/spinlock.o base/atomicops-internals-x86.o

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
	-rm -f lib*.a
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
