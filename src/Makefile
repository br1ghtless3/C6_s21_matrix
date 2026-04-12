CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Werror
AR      = ar
ARFLAGS = rcs

SRC_FILES  = s21_matrix.c
OBJ_FILES  = s21_matrix.o
LIB_NAME   = s21_matrix.a

TEST_SRC   = tests.c
TEST_BIN   = test_runner

CHECK_LIBS = -lcheck -lsubunit -lm -lrt -lpthread

.PHONY: all clean test gcov_report rebuild s21_matrix.a

all: s21_matrix.a

s21_matrix.a:
	$(CC) $(CFLAGS) -c $(SRC_FILES) -o $(OBJ_FILES)
	$(AR) $(ARFLAGS) $(LIB_NAME) $(OBJ_FILES)
	ranlib $(LIB_NAME)

test: s21_matrix.a
	$(CC) $(CFLAGS) $(TEST_SRC) $(LIB_NAME) $(CHECK_LIBS) -o $(TEST_BIN)
	./$(TEST_BIN)

gcov_report: clean
	$(CC) $(CFLAGS) --coverage -c $(SRC_FILES) -o $(OBJ_FILES)
	$(AR) $(ARFLAGS) $(LIB_NAME) $(OBJ_FILES)
	$(CC) $(CFLAGS) --coverage $(TEST_SRC) $(LIB_NAME) $(CHECK_LIBS) -o $(TEST_BIN)
	./$(TEST_BIN)
	lcov -t "s21_matrix" -o coverage.info -c -d . --ignore-errors unused
	lcov --remove coverage.info '/usr/*' '*tests.c*' -o coverage.info --ignore-errors unused
	genhtml -o report coverage.info
	@echo "Отчет готов: ./report/index.html"

clean:
	rm -rf *.o *.a $(TEST_BIN) *.gcda *.gcno *.info report

rebuild: clean all