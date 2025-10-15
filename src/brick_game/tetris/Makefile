CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Igui/cli -O0
TFLAGS = -lncursesw -lcheck -pthread -lm -lgcov -lsubunit
GFLAGS = --coverage

SRC = game/tetris.cpp  game/game_logic.c game/tetris_core.c ../../gui/cli/cli.c
OBJ = $(SRC:.c=.o)
NAME = tetris

PREFIX ?= $(HOME)/.local/bin

TEST_SRC_FILES =  game/game_logic.c game/tetris_core.c ../../gui/cli/cli.c tests/tests.c
TEST_OBJ_FILES = $(TEST_SRC_FILES:.c=.o)
TEST_NAME = test_game

all: $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) $(TFLAGS) -o $@

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_NAME)

$(TEST_NAME): $(TEST_OBJ_FILES)
	@$(CC) $(CFLAGS) $(GFLAGS) $(TEST_OBJ_FILES) $(TFLAGS) -o $@
	@./$(TEST_NAME)


gcov_report: $(TEST_NAME)
	@$(CC) $(CFLAGS) $(GFLAGS) $(TEST_SRC_FILES) $(COV_SRC) $(TFLAGS) -o $(TEST_NAME)
	@./$(TEST_NAME)
	@lcov --capture --directory . --output-file coverage.info
	@lcov --remove coverage.info '*/cli.c' --output-file coverage_filtered.info
	@genhtml coverage_filtered.info --output-directory coverage_html
	@xdg-open coverage/index.html

clean:
	@rm -rf $(OBJ) $(NAME) $(TEST_OBJ_FILES) $(TEST_NAME) \
*.gcda *.gcno *.gcov *.hsc *.dvi *.log *.aux *.info ../../gui/cli/*.gcda ../../gui/cli/*.gcno coverage_html tests/*.gcda tests/*.gcno

install: $(NAME)
	@echo "Введите путь для установки (по умолчанию: $(PREFIX)):"
	@read path && \
	if [ "$$path" = "" ]; then \
		INSTALL_PATH=$(PREFIX); \
	else \
		INSTALL_PATH=$$path; \
	fi; \
	mkdir -p "$$INSTALL_PATH/tetris_s21" && \
	mv $(NAME) "$$INSTALL_PATH/tetris_s21/$(NAME)" && \
	chmod +x "$$INSTALL_PATH/tetris_s21/$(NAME)" && \
	REAL_PATH=$$(realpath "$$INSTALL_PATH"); \
	echo "✅ Установлено в: $$REAL_PATH/tetris_s21"

uninstall:
	@echo -n "Введите путь для удаления [$(PREFIX)]: "
	@read path_input; \
	if [ -z "$$path_input" ]; then \
		INSTALL_PATH=$(PREFIX); \
	else \
		INSTALL_PATH=$$path_input; \
	fi; \
	REAL_PATH=$$(realpath "$$INSTALL_PATH"); \
	rm -rf "$$REAL_PATH/tetris_s21/" && \
	$(MAKE) clean; \
	echo "❌ Удалено из: $$REAL_PATH/tetris_s21"

dvi:
	latex manual.tex
	xdvi manual.dvi

PACKAGE_NAME = ../../tetris_arch
ARCHIVE_NAME = tetris_arch.tar.gz
PR_FILES = ../../gui/ ../../brick_game/


dist:
	@mkdir -p $(PACKAGE_NAME)
	@$(MAKE) clean
	@cp -r $(PR_FILES) $(PACKAGE_NAME)
	@tar -czvf $(PACKAGE_NAME).tar.gz $(PACKAGE_NAME)
	@rm -rf $(PACKAGE_NAME)
	@echo "Дистрибутивный архив ../../$(ARCHIVE_NAME).tar.gz создан"