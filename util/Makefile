UTIL_TARGETS := bchenc lplr_checksum lzma
#CFLAGS = -Wall -O0 -g -Wno-unused-result

# The preconfig rules below move each host tool into bin/. Ensure bin/ exists
# first: fresh clones do not contain the (ignored) directory, and a stale
# regular file named bin would otherwise make 'mv ... bin' overwrite it.
preconfig::
	@[ -d bin ] || { rm -f bin; mkdir -p bin; }

distclean clean all preconfig::
	@for f in $(UTIL_TARGETS) ; do \
	    [ ! -d $$f ] && continue; \
	    $(MAKE) -C $$f $@ || exit 1; \
	done

disclean ::
	-rm -rf bin/*

.PHONY: all preconfig distclean clean

Makefile: ;
