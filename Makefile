CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
LDFLAGS = -lglfw -lGLEW -lGL -lm -ldl -lpthread

SRC = \
    main.c \
    compositor.c \
    renderer.c \
    surface.c \
    window.c

OBJ = $(SRC:.c=.o)

all: compositor

compositor: $(OBJ)
	$(CC) $(OBJ) -o compositor $(LDFLAGS)

clean:
	rm -f $(OBJ) compositor
