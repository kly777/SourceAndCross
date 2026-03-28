all: fmt main.c sac.exe


sac.exe: main.c
	gcc -o sac.exe main.c


main.c: src/main.pre.c
	cp src/main.pre.c main.c

fmt:
	clang-format -i src/main.orig.c

clean:
	rm -f main.c sac.exe
