CC=gcc
CFLAGS = -Wall -Wextra -MMD -O3
LDFLAGS= -lm
LDLIBS=

INC_DIRS = $(sort $(dir $(wildcard $(SRC)/*/*.h)))
CPPFLAGS = $(addprefix -I,$(INC_DIRS))

GEN_SRCS=$(SRC)/rng/rng_zig_layers.c

NAME=mainmat
SRC=src
OBJ=obj
BIN=bin
TEST=test

LIB_SRCS= $(wildcard $(SRC)/*/*.c) $(GEN_SRCS)
BIN_SRCS= $(wildcard $(SRC)/*.c)
ALL_SRCS= $(BIN_SRCS) $(LIB_SRCS)

DEPS=$(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))
BINS=$(patsubst $(SRC)/%.c,$(BIN)/%,$(BIN_SRCS))

BIN_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(BIN_SRCS))
LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))
ALL_OBJS=$(LIB_OBJS) $(BIN_OBJS)

TEST_SRCS=$(wildcard $(TEST)/*.c)
TEST_BINS=$(patsubst $(TEST)/%.c,$(BIN)/$(TEST)/%,$(TEST_SRCS))

all: $(BINS)

debug:
	@echo $(TEST_SRCS)
	@echo $(TEST_BINS)
	@echo $(ALL_OBJS)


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

test: $(TEST_BINS)
	@$(TEST)/run_tests.sh $^

$(BIN)/$(TEST)/%: $(TEST)/%.c $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@

watch:
	@find * -type f | entr -c make test

clean-build:
	@rm -rf $(OBJ) $(BIN)

clean-image:
	@rm -rf image.ppm

clean-gen:
	@rm -rf src/rng/rng_zig_layers.c

clean-test:
	@rm -rf $(BIN)/$(TEST)

clean: clean-build clean-image clean-gen clean-test

.PHONY: all run test watch open clean clean-gen clean-test clean-all
.SECONDARY: $(ALL_OBJS)
-include $(DEPS)
