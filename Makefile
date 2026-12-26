CC ?= cc
.PHONY: test lib clean
test:
	$(CC) -DVE_HOST_TEST -Iinclude -Itest -Wall test/test.c src/vintageext.c -o t && ./t && rm t
lib:
	i686-w64-mingw32-gcc -O2 -Wall -Iinclude -c src/vintageext.c -o v32.o
	i686-w64-mingw32-ar rcs libvintageext.a v32.o
	x86_64-w64-mingw32-gcc -O2 -Wall -Iinclude -c src/vintageext.c -o v64.o
	x86_64-w64-mingw32-ar rcs libvintageext64.a v64.o
clean:
	rm -f t *.o *.a
