CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
LDLIBS = -lraylib -lm -lpthread -ldl -lrt -lX11
TARGET = anime_system

all: $(TARGET)

$(TARGET): main.cpp AnimeData.h AnimeUI.h Auth.h PlatformIO.h TradeClient.h EmbeddedServer.h RouteGenerator.h DungeonScript.h
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

selftest: $(TARGET)
	./$(TARGET) --selftest

clean:
	rm -f $(TARGET)

.PHONY: all run selftest clean
