G++ = g++
G++FLAGS = -std=c++17 -Wall -I. $(shell pkg-config --cflags freetype2)
LDFLAGS = -lSDL2 -lSDL2_mixer -lGLEW -lGL -lfreetype

SGG_SRCS = sgg/graphics.cpp sgg/GLbackend.cpp sgg/shader.cpp \
           sgg/texture.cpp sgg/fonts.cpp sgg/AudioManager.cpp \
           sgg/audio.cpp sgg/lodepng.cpp

GAME_SRCS = Main.cpp Game.cpp

SGG_OBJS = $(SGG_SRCS:.cpp=.o)
GAME_OBJS = $(GAME_SRCS:.cpp=.o)

ALL_OBJS = $(GAME_OBJS) $(SGG_OBJS)

TARGET = game

all: $(TARGET)

$(TARGET): $(ALL_OBJS)
	$(G++) $(ALL_OBJS) $(LDFLAGS) -o $(TARGET)
	@echo ""
	@echo "Build successful! Run with: ./$(TARGET)"

%.o: %.cpp
	$(G++) $(G++FLAGS) -c $< -o $@

clean:
	rm -f $(ALL_OBJS) $(TARGET)
	@echo "Cleaned build files"

run: all
	./$(TARGET)

.PHONY: all clean run
