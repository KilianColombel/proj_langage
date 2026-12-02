#########################
###     Makefile      ###
#########################


#####   variables   #####

CC = gcc
YY = flex
CFLAGS = -I src -DDEBUG -MMD -MP

#       $(wildcard motif)
SRC =   $(shell find src -name '*.c')
LEX =   $(shell find src -name '*.l')

#      	$(patsubst motif_initial,motif_final,liste)
OBJ =   $(patsubst src/%.c,build/%.o,$(SRC))
OBJ +=  $(patsubst src/%.l,build/%.yy.o,$(LEX))

DEP = $(OBJ:.o=.d)


#####    autre    #####

.SECONDARY:
.PHONY: all run clean doc


#####   commands   #####

all: prog.exe

run: prog.exe
	./prog.exe grammars/gram

doc:
	doxygen Doxyfile

clean:
	rm -rf build prog.exe


#####    rules     #####

prog.exe: $(OBJ)
	$(CC) $^ -o $@

build/%.yy.c: src/%.l
	mkdir -p $(dir $@)
	$(YY) -o $@ $<

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

build/%.o: build/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -c -o $@

-include $(DEP)
