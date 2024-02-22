CFLAGS = -Wall -Wextra -Werror -std=c11
LIBS = -lcheck -lm -lsubunit
GCOVFLAGS = -fprofile-arcs -ftest-coverage

SRCDIR = arithmetics comparison converters other
SRC = $(foreach dir,$(SRCDIR),$(wildcard $(dir)/*.c))
OBJ = $(SRC:.c=.o)

EXECUTABLE = program
LIBRARY = s21_decimal.a
HEADER = src/s21_decimal.h

TESTSRCDIR = TESTSSS
TESTSRC = $(wildcard $(TESTSRCDIR)/*.c)
TESTOBJ = $(TESTSRC:.c=.o)
TESTEXECUTABLE = test

GCOVFILES = $(SRC) $(TESTSRC)
GCOVHTML = gcov_report/index.html

.PHONY: all clean test s21_decimal.a gcov_report

all: $(LIBRARY)

test: $(TESTEXECUTABLE)
	./$(TESTEXECUTABLE)

$(EXECUTABLE): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(LIBRARY): $(OBJ)
	ar rcs $@ $^

$(TESTEXECUTABLE): $(TESTOBJ) $(LIBRARY)
	$(CC) $(CFLAGS) $(GCOVFLAGS) -o $@ $^ $(LIBS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c -o $@ $<

gcov_report: gcov_report_dir $(GCOVHTML)

gcov_report_dir:
	mkdir -p gcov_report

$(GCOVHTML): $(GCOVFILES)
	$(CC) $(CFLAGS) $(GCOVFLAGS) -o $(TESTEXECUTABLE) $(GCOVFILES) $(LIBS)
	./$(TESTEXECUTABLE)
	gcovr -r . --html --html-details -o $(GCOVHTML)

clean:
	rm -f $(OBJ) $(EXECUTABLE) $(LIBRARY) $(TESTOBJ) $(TESTEXECUTABLE) $(GCOVHTML) *.gc* *.o
