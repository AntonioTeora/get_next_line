#!/bin/sh

set -eu

mkdir -p tests/fixtures
: > tests/fixtures/empty.txt
printf 'single line\n' > tests/fixtures/one.txt
printf 'first\nsecond' > tests/fixtures/no_end.txt
printf '\nalpha\nbeta\ngamma' > tests/fixtures/mixed.txt
printf 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789\n' > tests/fixtures/long.txt
printf 'A1\nA2\nA3' > tests/fixtures/bonus_a.txt
printf 'B1\nB2' > tests/fixtures/bonus_b.txt

for size in 1 2 42 100 10000000
do
	cc -Wall -Wextra -Werror -D BUFFER_SIZE=$size \
		get_next_line.c get_next_line_utils.c tests/test_mandatory.c \
		-o tests/test_mandatory_$size
	valgrind --quiet --leak-check=full --error-exitcode=99 \
		./tests/test_mandatory_$size
done

cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c \
	tests/test_mandatory.c -o tests/test_mandatory_default
valgrind --quiet --leak-check=full --error-exitcode=99 \
	./tests/test_mandatory_default

printf 'Hello\nworld' | valgrind --quiet --leak-check=full \
	--error-exitcode=99 ./tests/test_mandatory_default -

cc -Wall -Wextra -Werror -D BUFFER_SIZE=2 \
	get_next_line_bonus.c get_next_line_utils_bonus.c tests/test_bonus.c \
	-o tests/test_bonus
valgrind --quiet --leak-check=full --error-exitcode=99 \
	./tests/test_bonus
