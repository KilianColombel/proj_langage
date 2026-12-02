CC = gcc
YY = flex
CFLAGS = -I src -DDEBUG -MMD -MP

#       $(wildcard motif)
SRC =   $(shell find src -name '*.c')
LEX =   $(shell find src -name '*.lex')

#      	$(patsubst motif_initial,motif_final,liste)
OBJ =   $(patsubst src/%.c,build/%.o,$(SRC))
OBJ +=  $(patsubst src/%.lex,build/%.yy.o,$(LEX))

DEP = $(OBJ:.o=.d)

.SECONDARY:
.PHONY: all run clean

all: prog.exe

run: prog.exe
	cat grammars/gram | ./prog.exe

clean:
	rm -rf build prog.exe

############################################

prog.exe: $(OBJ)
	$(CC) $^ -o $@

build/%.yy.c: src/%.lex
	mkdir -p $(dir $@)
	$(YY) -o $@ $<

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

build/%.o: build/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

-include $(DEP)