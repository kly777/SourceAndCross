all: fmt tic.exe main.cp.c tokened.exe tokeneded.out cmp main.target.c tic_displayed.exe

clean:
	rm -f tic.exe
	rm -f main.cp.c
	rm -f tokened.c
	rm -f tokened.exe
	rm -f tokeneded.c

tic.exe: main.c main.cp.c
	gcc -o tic.exe main.c
	./tic.exe

main.cp.c: main.c
	cp main.c main.cp.c

tokened.c: main.cp.c
	./tic.exe > tokened.c

tokened.exe: tokened.c main.cp.c
	gcc -o tokened.exe tokened.c

tokeneded.out: tokened.exe
	./tokened.exe > tokeneded.c

cmp: tokened.c tokeneded.c
	diff tokened.c tokeneded.c

fmt:
	clang-format -i main.c

main.target.c: main.c
	./tic.exe

tic_displayed.exe: main.target.c
	gcc -o tic_displayed.exe main.target.c
