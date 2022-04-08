
.PHONY: bmp clean

NAME := bmp

$(NAME):
	clang -O3 -lSDL2 src/*.c -o "$@.out"

clean:
	$(RM) "$(NAME).out"
