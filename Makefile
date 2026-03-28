all: fmt main.c test

play: main.c
	gcc -o game main.c
	./game

game: main.c
	gcc -o game main.c > /dev/null 2>&1
	python test.py game.exe > /dev/null

test: fmt main.c game
	python test.py game.exe

main.c: src/main.pre.c
	cp src/main.pre.c main.c

fmt:
	clang-format -i src/*

clean:
	rm -f main.c game.exe
