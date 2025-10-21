# Компилятор и флаги
CC = gcc
CXX = g++

# Автопоиск Qt инструментов
CC = gcc
CXX = g++
MOC = $(shell find /usr -name moc -executable 2>/dev/null | head -n1)

ifeq ($(MOC),)
	$(warning "moc not found in /usr, trying which...")
	MOC = $(shell which moc 2>/dev/null)
endif

ifeq ($(MOC),)
	$(error "moc not found! Install qt6-base-dev")
endif

CFLAGS = -Wall -Wextra -Werror -std=c11
CXXFLAGS = -Wall -Wextra -Werror -std=c++17
LDFLAGS = -lncurses

CFLAGS = -Wall -Wextra -Werror -std=c11
CXXFLAGS = -Wall -Wextra -Werror -std=c++17
LDFLAGS = -lncurses
COVFLAGS = -fprofile-arcs -ftest-coverage

# Директории
PREFIX = /opt/brick_game

# Цели
.PHONY: all cli desktop test install uninstall clean dvi dist coverage info

all: cli desktop

# ==================== ИСХОДНЫЕ ФАЙЛЫ ====================

# CLI версия (ncurses)
CLI_C_SRC = \
    gui/cli/cli_menu.c \
    gui/cli/cli.c \
    brick_game/tetris/game/main_tetris.c \
    brick_game/tetris/game/tetris_core.c \
    brick_game/tetris/game/game_logic.c

CLI_CXX_SRC = \
    brick_game/snake/main_snake.cpp

CLI_OBJ = $(CLI_C_SRC:%.c=%.o) $(CLI_CXX_SRC:%.cpp=%.o)

# Desktop версия (Qt)
DESKTOP_CXX_SRC = \
    gui/desktop/desktop_menu.cpp \
    gui/desktop/game_adapter.cpp \
    gui/desktop/snake_adapter.cpp \
    gui/desktop/tetris_adapter.cpp \
    gui/desktop/view.cpp

DESKTOP_OBJ = $(DESKTOP_CXX_SRC:%.cpp=%.o)

# MOC файлы
MOC_HEADERS = \
    gui/desktop/view.h

MOC_SRC = $(MOC_HEADERS:%.h=%.moc.cpp)
MOC_OBJ = $(MOC_SRC:%.cpp=%.o)

# Общие исходники
COMMON_C_SRC = \
    brick_game/tetris/game/tetris_core.c \
    brick_game/tetris/game/game_logic.c

COMMON_CXX_SRC = \
    brick_game/snake/controller/controller.cpp \
    brick_game/snake/model/model.cpp

COMMON_OBJ = $(COMMON_C_SRC:%.c=%.o) $(COMMON_CXX_SRC:%.cpp=%.o)

# Тесты
TEST_CXX_SRC = \
    brick_game/tests/tests.cpp

TEST_OBJ = $(TEST_CXX_SRC:%.cpp=%.o) $(COMMON_CXX_SRC:%.cpp=%.o)

# ==================== ПРАВИЛА СБОРКИ ====================

# CLI версия
cli: cli_brick_game

cli_brick_game: $(CLI_OBJ) $(COMMON_OBJ)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

# Desktop версия
desktop: desktop_brick_game

desktop_brick_game: $(DESKTOP_OBJ) $(MOC_OBJ) $(COMMON_OBJ)
	$(CXX) $(CXXFLAGS) $^ `pkg-config --cflags --libs Qt6Core Qt6Widgets Qt6Gui` -o $@

# Тесты
test: test_snake

test_snake: $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $(COVFLAGS) $^ -lgtest -lgtest_main -lpthread -o $@
	./test_snake

# Генерация MOC файлов
gui/desktop/%.moc.cpp: gui/desktop/%.h
	$(MOC) $< -o $@

# Покрытие кода
coverage: test_snake
	lcov --capture --directory . --output-file coverage.info
	lcov --remove coverage.info '*/usr/*' '*/tests/*' --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report
	@echo "Coverage report: coverage_report/index.html"

# Установка
install: cli desktop
	mkdir -p $(PREFIX)/bin
	cp cli_brick_game desktop_brick_game $(PREFIX)/bin/
	@echo "Installed to $(PREFIX)/bin"

# Удаление
uninstall:
	rm -f $(PREFIX)/bin/cli_brick_game $(PREFIX)/bin/desktop_brick_game
	@echo "Uninstalled from $(PREFIX)/bin"

# Документация
dvi:
	doxygen Doxyfile 2>/dev/null || echo "Install doxygen for documentation"

# Дистрибутив
dist:
	tar -czf brick_game.tar.gz --exclude="*.o" --exclude="*.hsc" --exclude=".git" .

# Информация
info:
	@echo "=== Available targets ==="
	@echo "all       - Build both versions"
	@echo "cli       - Build CLI version (ncurses)"
	@echo "desktop   - Build desktop version (Qt)"
	@echo "test      - Build and run tests"
	@echo "coverage  - Generate coverage report"
	@echo "install   - Install to $(PREFIX)"
	@echo "uninstall - Remove installation"
	@echo "dvi       - Generate documentation"
	@echo "dist      - Create distribution package"
	@echo "clean     - Clean build files"

# Очистка
clean:
	rm -f $(CLI_OBJ) $(DESKTOP_OBJ) $(COMMON_OBJ) $(TEST_OBJ) $(MOC_OBJ) $(MOC_SRC)
	rm -f cli_brick_game desktop_brick_game test_snake
	rm -rf *.gcda *.gcno coverage.info coverage_report
	rm -rf *.hsc
	@echo "All build files cleaned"

# Правила компиляции
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) `pkg-config --cflags Qt6Core Qt6Widgets Qt6Gui` -c $< -o $@