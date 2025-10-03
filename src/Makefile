CXX = g++
CXXFLAGS = $(shell pkg-config --cflags Qt6Widgets)
LIBS = $(shell pkg-config --libs Qt6Widgets)

SRC = main.cpp \
      gui/desktop/qt_view.cpp \
      brick_game/snake/model/model.cpp \
      brick_game/snake/controller/controller.cpp

snake: $(SRC)
	$(CXX) $(CXXFLAGS) -o snake $(SRC) $(LIBS)

clean:
	rm -f snake

