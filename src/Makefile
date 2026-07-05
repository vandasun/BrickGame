#Ubuntu 24.04
#sudo apt install libgtk-4-dev
#sudo apt install libgtkmm-4.0-dev 

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra 
LDFLAGS_CONSOLE = -lncurses -ltinfo
GTKMMFLAGS = `pkg-config --cflags gtkmm-4.0`
GTKMMLIBS = `pkg-config --libs gtkmm-4.0`
SRC_DIR = .
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
LIB_DIR = $(BUILD_DIR)/lib
TEST_DIR = $(BUILD_DIR)/tests
INSTALL_DIR = install
DIST_DIR = dist
DIST_NAME = brick_game.tar
SNAKE_LIB_NAME = libsnake.a
TETRIS_LIB_NAME = libtetris.a

SNAKE_BACKEND_SRCS = $(wildcard ./brick_game/snake/*.cc)
SNAKE_BACKEND_OBJS = $(patsubst ./%.cc,$(OBJ_DIR)/%.o,$(SNAKE_BACKEND_SRCS))

TETRIS_BACKEND_SRCS = $(wildcard ./brick_game/tetris/*.c*)
TETRIS_BACKEND_OBJS = $(patsubst ./%.c,$(OBJ_DIR)/%.o,$(filter %.c,$(TETRIS_BACKEND_SRCS))) \
                      $(patsubst ./%.cc,$(OBJ_DIR)/%.o,$(filter %.cc,$(TETRIS_BACKEND_SRCS)))

CONSOLE_SRCS = $(wildcard ./gui/console/*.c)
GUI_SRCS = $(wildcard ./gui/desktop/*.cc)
TEST_SRCS = $(wildcard ./tests/*.cc)


#########################################
# Build all
#########################################
.PHONY: all clean snake_lib tetris_lib 
all: clean uninstall console GUI install

console: snake_lib tetris_lib
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CONSOLE_SRCS) console_snake.cc $(LIB_DIR)/$(SNAKE_LIB_NAME) -o $(BUILD_DIR)/snake_console $(LDFLAGS_CONSOLE)
	$(CXX) $(CXXFLAGS) $(CONSOLE_SRCS) console_tetris.cc $(LIB_DIR)/$(TETRIS_LIB_NAME) -o $(BUILD_DIR)/tetris_console $(LDFLAGS_CONSOLE)
	rm -rf $(OBJ_DIR)

GUI: snake_lib tetris_lib
	@mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) &&cmake .. && make 

snake_lib: $(LIB_DIR)/$(SNAKE_LIB_NAME)

$(LIB_DIR)/$(SNAKE_LIB_NAME): $(SNAKE_BACKEND_OBJS) $(COMMON_OBJS)
	@mkdir -p $(@D)
	ar rcs $@ $^

tetris_lib: $(LIB_DIR)/$(TETRIS_LIB_NAME)

$(LIB_DIR)/$(TETRIS_LIB_NAME): $(TETRIS_BACKEND_OBJS) $(COMMON_OBJS)
	@mkdir -p $(@D)
	ar rcs $@ $^

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.cc
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

#########################################
# Installation
#########################################
.PHONY: install uninstall

install: clean console GUI
	mkdir -p $(INSTALL_DIR)
	cp -rf $(BUILD_DIR)/snake_console $(INSTALL_DIR)/
	cp -rf $(BUILD_DIR)/Snake_GUI $(INSTALL_DIR)/
	cp -rf $(BUILD_DIR)/tetris_console $(INSTALL_DIR)/
	cp -rf $(BUILD_DIR)/Tetris_GUI $(INSTALL_DIR)/

uninstall:
	rm -rf $(INSTALL_DIR)

play_snake_GUI:
	./install/Snake_GUI

play_tetris_GUI:
	./install/Tetris_GUI

play_snake:
	./install/snake_console

play_tetris:
	./install/tetris_console

#########################################
# Test
#########################################
.PHONY: test valgrind gcov_report clang_n clang_i

test: snake_lib
	@mkdir -p $(TEST_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) $(LIB_DIR)/$(SNAKE_LIB_NAME) -lgtest -lgtest_main -pthread -o $(TEST_DIR)/$@
	./$(TEST_DIR)/$@

valgrind: test
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose ./$(TEST_DIR)/test

gcov_report: snake_lib
	@mkdir -p $(TEST_DIR)
	$(CXX) --coverage $(CXXFLAGS)  $(SNAKE_BACKEND_SRCS) $(TEST_SRCS) -lgtest -lgtest_main -pthread -o $(TEST_DIR)/test -lsubunit  -lgcov
	cd $(TEST_DIR)
	./$(TEST_DIR)/test
	lcov --ignore-errors mismatch,gcov --no-external  -t "test" -o $(BUILD_DIR)/test.info -c -d .
	lcov --ignore-errors unused --remove $(BUILD_DIR)/test.info "controller*" -o $(BUILD_DIR)/test_filtered.info
	genhtml -o report $(BUILD_DIR)/test_filtered.info
	rm -rf tmp
	rm -rf $(BUILD_DIR)/*.info
	rm -rf $(BUILD_DIR)/*.gcda
	rm -rf $(BUILD_DIR)/*.gcno
	firefox report/index.html

clang_i:
	find . -path ./build -prune -o -regex '.*\.\(cc\|c\|h\)' -exec clang-format -style='{BasedOnStyle: Google}' -i {} \;

clang_n:
	find . -path ./build -prune -o -regex '.*\.\(cc\|c\|h\)' -exec clang-format -style='{BasedOnStyle: Google}' -n {} \;

#########################################
# dist dvi
#########################################
.PHONY: dist clean_dist dvi

dist: clean_dist
	mkdir -p ${DIST_DIR}
	cp -rf brick_game ${DIST_DIR}/brick_game
	cp -rf gui ${DIST_DIR}/gui
	cp -rf docs ${DIST_DIR}/
	cp -rf $(TEST_DIR) ${DIST_DIR}/
	cp -rf *.cc ${DIST_DIR}/
	cp -rf *.h ${DIST_DIR}/
	cp -rf *.txt ${DIST_DIR}/
	cp -rf Makefile ${DIST_DIR}/
	tar -czvf $(DIST_NAME) ${DIST_DIR}
	rm -rf ${DIST_DIR}

clean_dist:
	rm -rf $(DIST_NAME)

dvi:
	nano ./docs/README.md 

#########################################
# Clean
#########################################
.PHONY: clean clean_all

clean:
	rm -rf $(BUILD_DIR)

clean_all: clean clean_dist uninstall
	rm -rf ./report


