test:test.o libtest.so
	g++ -o test test.o -ldl
	rm *.o

test.o:test.cpp
	g++ -o test.o -c test.cpp -ldl

libtest.so:a.h a1.cpp a2.cpp 
	g++ -fpic -shared -o libtest.so a1.cpp a2.cpp
