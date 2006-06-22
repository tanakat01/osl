-include makefile.local
ETAGS ?= etags
JOBS ?= -j2

all : 
	$(MAKE) $(JOBS) -C lib
ifeq ($(USE_GPL_POOL_ALLOCATOR),1)
else
	$(MAKE) $(JOBS) -C lib/third_party/tcmalloc
endif
	$(MAKE) $(JOBS) -C test
	$(MAKE) $(JOBS) -C sample
prof : 
	$(MAKE) PROFILE=true $(JOBS) -C lib
#	$(MAKE) PROFILE=true $(JOBS) -C test mtdfTest
#	./test/mtdfTest 1>mtdfTest.log 2> mtdfTest.err
#	gprof ./test/mtdfTest > ./mtdfTest.prof
clean:
	$(MAKE) -C lib clean
	$(MAKE) -C release clean
	$(MAKE) -C test clean
	$(MAKE) -C sample clean
	$(MAKE) -C doc clean
cleandeps:
	rm -rf lib/.deps lib/.objs lib/lib*.a
	rm -rf release/.deps release/.objs release/lib*.a
	rm -rf sample/.deps sample/.objs
	rm -rf test/.deps test/.objs

tags:
	-rm TAGS
	for d in include/osl lib; do \
          find $$d \( -name "*.h" -o -name "*.cc" -o -name "*.tcc" \) -exec $(ETAGS) --append --language=c++ {} \;; \
	done
html:
	cd doc; $(MAKE)
