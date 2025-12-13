SOURCE = src/*.c
HEADERS = src/headers

CFLAGS = -Wall -Wextra -Werror -g -I${HEADERS}
LDFLAGS = -lSDL2 -lm

.PHONY: build run clean

build:
	gcc -o build/main $(SOURCE) ${CFLAGS} ${LDFLAGS}

run: build
	./build/main

clean:
	rm -rf build