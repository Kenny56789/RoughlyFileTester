
CC=clang
CFLAGS=-Wall -g
EXE=FileTester


all: $(EXE)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf *.dSYM *.o $(EXE)