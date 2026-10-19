#!/bin/bash
# Usage: ./run_tests.sh   (run from the folder with your .c/.h files, main.c and this script)
# Builds with several BUFFER_SIZEs, runs each test case, and compares output to the input file.

T=./gnl_tests_tmp
mkdir -p $T

# --- test inputs ---------------------------------------------------------
printf 'ab\ncd'                > $T/two_lines_no_nl.txt   # last line has no \n
printf 'ab\ncd\n'             > $T/two_lines.txt
printf '\n\n\n'               > $T/only_newlines.txt
printf ''                     > $T/empty.txt
printf 'single'               > $T/single_no_nl.txt
printf 'single\n'             > $T/single_nl.txt
printf 'a\n\nb\n\n\nc'        > $T/mixed_blank.txt
python3 -c "print('x'*5000)"  > $T/long_line.txt
python3 -c "print('\n'.join(str(i) for i in range(200)))" > $T/many_lines.txt

SIZES="1 2 3 7 42 9999 10000000"
FILES=$(ls $T/*.txt)
fail=0

for bs in $SIZES; do
	cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=$bs main.c get_next_line.c get_next_line_utils.c -o $T/gnl 2>$T/cc.err
	if [ $? -ne 0 ]; then
		echo "COMPILE FAIL (BUFFER_SIZE=$bs)"; cat $T/cc.err; fail=1; continue
	fi
	for f in $FILES; do
		$T/gnl "$f" raw > $T/out.txt 2>$T/err.txt
		code=$?
		if [ $code -ne 0 ] || ! cmp -s "$f" $T/out.txt || [ -s $T/err.txt ]; then
			echo "FAIL  BUFFER_SIZE=$bs  $(basename $f)  (exit=$code)"
			fail=1
		fi
	done
	# invalid fd must give NULL and not crash
	$T/gnl bad > /dev/null 2>&1 || { echo "FAIL  BUFFER_SIZE=$bs  bad fd (crash)"; fail=1; }
	# stdin
	printf 'hello\nworld' | $T/gnl - raw > $T/out.txt 2>&1
	printf 'hello\nworld' | cmp -s - $T/out.txt || { echo "FAIL  BUFFER_SIZE=$bs  stdin"; fail=1; }
done

# --- memory check on the trim-heavy cases (needs valgrind) ----------------
if command -v valgrind >/dev/null; then
	for bs in 1 42; do
		cc -g -D BUFFER_SIZE=$bs main.c get_next_line.c get_next_line_utils.c -o $T/gnl_vg
		for f in $T/two_lines.txt $T/two_lines_no_nl.txt $T/only_newlines.txt $T/mixed_blank.txt; do
			valgrind -q --leak-check=full --error-exitcode=42 $T/gnl_vg "$f" raw >/dev/null 2>$T/vg.txt
			if [ $? -eq 42 ]; then
				echo "VALGRIND FAIL  BUFFER_SIZE=$bs  $(basename $f)"
				head -n 12 $T/vg.txt
				fail=1
			fi
		done
	done
else
	echo "(valgrind not found, skipping memory checks; try -fsanitize=address instead)"
fi

rm -rf $T
[ $fail -eq 0 ] && echo "ALL OK" || echo "SOME TESTS FAILED"
