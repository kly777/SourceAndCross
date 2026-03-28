all: fmt main.c sac.exe

play: main.c
	gcc -o game main.c
	./game

game: main.c sac.exe
	gcc -o game main.c

test: fmt main.c sac.exe
	python test.py sac.exe
	make game
	python test.py game.exe

sac.exe: main.c
	gcc -o sac.exe main.c


main.c: src/main.pre.c
	cp src/main.pre.c main.c

fmt:
	clang-format -i src/*

clean:
	rm -f main.c sac.exe
