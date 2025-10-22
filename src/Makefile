CC = gcc
CXX = g++

CFLAGS = -Wall -Wextra -Werror -std=c11
CXXFLAGS = -Wall -Wextra -Werror -std=c++20
LDFLAGS = -lncurses
COVFLAGS = -fprofile-arcs -ftest-coverage

PREFIX = $(HOME)/Games


.PHONY: all cli desktop test install uninstall clean dvi dist coverage info

all: cli desktop

CLI_C_SRC = \
    gui/cli/cli_menu.c \
    gui/cli/cli.c \
    brick_game/tetris/game/main_tetris.c \
    brick_game/tetris/game/tetris_core.c \
    brick_game/tetris/game/game_logic.c

CLI_CXX_SRC = \
    brick_game/snake/main_snake.cpp

CLI_OBJ = $(CLI_C_SRC:%.c=%.o) $(CLI_CXX_SRC:%.cpp=%.o)

DESKTOP_CXX_SRC = \
    gui/desktop/desktop_menu.cpp \
    gui/desktop/snake_adapter.cpp \
    gui/desktop/tetris_adapter.cpp \
    gui/desktop/view.cpp

DESKTOP_OBJ = $(DESKTOP_CXX_SRC:%.cpp=%.o)

COMMON_C_SRC = \
    brick_game/tetris/game/tetris_core.c \
    brick_game/tetris/game/game_logic.c

COMMON_CXX_SRC = \
    brick_game/snake/controller/controller.cpp \
    brick_game/snake/model/model.cpp

COMMON_OBJ = $(COMMON_C_SRC:%.c=%.o) $(COMMON_CXX_SRC:%.cpp=%.o)

TEST_CXX_SRC = \
    brick_game/tests/tests.cpp

TEST_OBJ = $(TEST_CXX_SRC:%.cpp=%.o) $(COMMON_CXX_SRC:%.cpp=%.o)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


gui/desktop/%.o: gui/desktop/%.cpp
	$(CXX) $(CXXFLAGS) `pkg-config --cflags Qt6Core Qt6Widgets Qt6Gui` -c $< -o $@

cli: cli_brick_game

cli_brick_game: $(CLI_OBJ) $(COMMON_OBJ)
	@$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

desktop: desktop_brick_game

desktop_brick_game: $(DESKTOP_OBJ) $(COMMON_OBJ)
	@$(CXX) $(CXXFLAGS) $^ `pkg-config --cflags --libs Qt6Core Qt6Widgets Qt6Gui` -o $@


test: test_snake

test_snake: $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -lgtest -lgtest_main -lpthread -o $@
	./test_snake

coverage: clean
	$(CXX) $(CXXFLAGS) $(COVFLAGS) $(TEST_CXX_SRC) $(COMMON_CXX_SRC) -lgtest -lgtest_main -lpthread -o test_snake_cov
	./test_snake_cov
	lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
	lcov --remove coverage.info '*/usr/*' '*/tests/*' --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report
	@echo "Coverage report: coverage_report/index.html"
	@xdg-open coverage_report/index.html || open coverage_report/index.html || echo "Откройте coverage_report/index.html"

install: cli desktop
	@echo "Введите путь для установки (по умолчанию: $(PREFIX)):"
	@read path && \
	if [ "$$path" = "" ]; then \
		INSTALL_PATH=$(PREFIX); \
	else \
		INSTALL_PATH=$$path/brick_game_v2; \
	fi; \
	mkdir -p "$$INSTALL_PATH" && \
	cp cli_brick_game "$$INSTALL_PATH/cli_brick_game" && \
	cp desktop_brick_game "$$INSTALL_PATH/desktop_brick_game" && \
	chmod +x "$$INSTALL_PATH/cli_brick_game" && \
	chmod +x "$$INSTALL_PATH/desktop_brick_game" && \
	REAL_PATH=$$(realpath "$$INSTALL_PATH"); \
	echo "✅ Установлено в: $$REAL_PATH"

uninstall:
	@echo -n "Введите путь для удаления [$(PREFIX)]: "
	@read path_input; \
	if [ -z "$$path_input" ]; then \
		INSTALL_PATH=$(PREFIX); \
	else \
		INSTALL_PATH=$$path_input/brick_game_v2; \
	fi; \
	echo "Удаляем папку: $$INSTALL_PATH"; \
	rm -rf "$$INSTALL_PATH" && \
	echo "❌ Удалено: $$INSTALL_PATH"


dvi:
	latex brick_game/manual.tex
	xdvi manual.dvi


dist:
	mkdir archive
	tar -czf archive/brick_game.tar.gz --exclude="*.o" --exclude="*.gcno" --exclude="*.gcda" --exclude=".git" --exclude="archive" .


info:
	@echo "=== Available targets ==="
	@echo "all       - Build CLI and Desktop versions"
	@echo "cli       - Build CLI version (ncurses)"
	@echo "desktop   - Build Desktop version (Qt)"
	@echo "test      - Build and run tests"
	@echo "coverage  - Generate code coverage report"
	@echo "install   - Install with interactive path selection"
	@echo "uninstall - Uninstall with interactive path selection"
	@echo "dvi       - Generate documentation"
	@echo "dist      - Create distribution package"
	@echo "clean     - Clean all build files"


clean:
	@rm -f $(CLI_OBJ) $(DESKTOP_OBJ) $(COMMON_OBJ) $(TEST_OBJ)
	@rm -f cli_brick_game desktop_brick_game test_snake test_snake_cov
	@rm -rf *.gcda *.gcno *.gcov coverage.info coverage_report
	@rm -rf *.gz *.aux *.dvi *.log
	@rm -rf *.hsc
	@rm -rf archive
	@echo "Все файлы сборки удалены"


