allocator: allocator_main.o allocator.o
	gcc -Wall -std=c99 -g allocator_main.o allocator.o -o allocator 

allocator_main.o: allocator_main.c allocator.h
	gcc -Wall -std=c99 -c -g allocator_main.c

allocator.o: allocator.c allocator.h
	gcc -Wall -std=c99 -c -g allocator.c

clean:
	rm -f *.o allocator