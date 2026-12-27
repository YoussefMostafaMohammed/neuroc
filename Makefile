CC=gcc
CFLAGS = -Wall -Wextra -MMD -O3
LDFLAGS= -lm
LDLIBS=

INC_DIRS = $(sort $(dir $(wildcard $(SRC)/*/*.h)))
CPPFLAGS = $(addprefix -I,$(INC_DIRS))

NAME=mainmat
GEN_SRCS=$(SRC)/rng/rng_zig_layers.c

SRC=src
OBJ=obj
BIN=bin

LIB_SRCS= $(wildcard $(SRC)/*/*.c) $(GEN_SRCS)
BIN_SRCS= $(wildcard $(SRC)/*.c)
ALL_SRCS= $(BIN_SRCS) $(LIB_SRCS)

DEPS=$(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))
BINS=$(patsubst $(SRC)/%.c,$(BIN)/%,$(BIN_SRCS))

BIN_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(BIN_SRCS))
LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))

all: $(BINS)

image.ppm: $(BIN)/rng_image
	@$(BIN)/rng_image

open: image.ppm
	@xdg-open  image.ppm

$(BIN)/%: $(OBJ)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDLIBS) $(LDFLAGS) $^ -o $@

$(SRC)/rng/rng_zig_layers.c:$(BIN)/rng_zig_layers_gen
	$< > $@

$(BIN)/rng_zig_layers_gen: $(SRC)/rng_zig_layers_gen.c 
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -c -o $@

run: $(BIN)/$(NAME)
	@./$<

watch:
	@find * -type f | entr -c make run -B

clean:
	@rm -rf $(OBJ) $(BIN) image.ppm

clean-gen: clean
	@rm -rf src/rng/rng_zig_layers

.PHONY: all run watch clean open clean-gen

-include $(DEPS)
