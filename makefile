CFLAGS = -Wall -Wshadow -std=c99 -g --pedantic -Werror -Wvla
TEST = -DTEST_DIVIDE -DTEST_INTERLEAVE -DTEST_SHUFFLE
GCC = gcc $(CFLAGS) $(TEST)
EXEC = hw7
OBJS = main.o shuffle.o
VALGRIND = valgrind --tool=memcheck --leak-check=yes --verbose --log-file=valgrind-out.txt

$(EXEC): $(OBJS) shuffle.h
	$(GCC) -no-pie $(OBJS) -o $(EXEC)

test: $(EXEC)
	./$(EXEC) 4 | sort > output4
	./$(EXEC) 8 | sort > output8
	./$(EXEC) 11 | sort > output11
	diff -w output4 expected/expected4
	diff -w output8 expected/expected8
	diff -w output11 expected/expected11

memory: $(EXEC)
	$(VALGRIND) ./$(EXEC) 4
	$(VALGRIND) ./$(EXEC) 8
	$(VALGRIND) ./$(EXEC) 11

main.o: main.c shuffle.h
	$(GCC) -c main.c

shuffle.o: shuffle.c shuffle.h
	$(GCC) -c shuffle.c