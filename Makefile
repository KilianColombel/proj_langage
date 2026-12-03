#########################
###     Makefile      ###
#########################


#####   variables   #####

CC = gcc
YY = flex
CFLAGS = -I src -MMD -MP
BUILD_DIR ?= build
TARGET ?= prog.exe

#       $(wildcard motif)
SRC =   $(shell find src -name '*.c')
LEX =   $(shell find src -name '*.l')

#      	$(patsubst motif_initial,motif_final,liste)
OBJ =   $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRC))
OBJ +=  $(patsubst src/%.l,$(BUILD_DIR)/%.yy.o,$(LEX))

DEP = $(OBJ:.o=.d)


#####    autre    #####

.SECONDARY:
.PHONY: all dbg run clean doc


#####   commands   #####

all: $(TARGET)

dbg:
	$(MAKE) BUILD_DIR=build/dbg TARGET=dbg_prog.exe CFLAGS="-I src -DDEBUG -MMD -MP -g -O0" all

run: prog.exe
	./prog.exe grammars/gram

doc:
	doxygen Doxyfile

clean:
	rm -rf build prog.exe dbg_prog.exe


#####    rules     #####

$(TARGET): $(OBJ)
	$(CC) $^ -o $@

$(BUILD_DIR)/%.yy.c: src/%.l
	mkdir -p $(dir $@)
	$(YY) -o $@ $<

$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

$(BUILD_DIR)/%.o: $(BUILD_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

-include $(DEP)
