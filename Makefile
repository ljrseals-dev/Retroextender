test:
	cc -DRE_HOST_TEST -Wall test.c retroext.c -o t && ./t && rm t
lib:
	i686-w64-mingw32-gcc -O2 -Wall -c retroext.c && i686-w64-mingw32-ar rcs libretroext.a retroext.o
	x86_64-w64-mingw32-gcc -O2 -Wall -c retroext.c -o retroext64.o && x86_64-w64-mingw32-ar rcs libretroext64.a retroext64.o
