all: tic.exe main.cp.c tokened.exe tokeneded.out cmp

clean:
	rm -f tic.exe
	rm -f main.cp.c
	rm -f tokened.c
	rm -f tokened.exe
	rm -f tokeneded.c

tic.exe: main.c main.cp.c
	gcc -o tic.exe main.c

main.cp.c: main.c
	cp main.c main.cp.c

tokened.c: main.cp.c
	./tic.exe > tokened.c

tokened.exe: tokened.c
	gcc -o tokened.exe tokened.c

tokeneded.out: tokened.exe
	./tokened.exe > tokeneded.c

cmp: tokened.c tokeneded.c
	diff tokened.c tokeneded.c
