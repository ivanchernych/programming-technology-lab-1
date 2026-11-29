# Сборка: из папки bin выполнить   make -f MakeFile
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I../include
SRC      = $(wildcard ../src/*.cpp)
HDR      = $(wildcard ../include/*.h)
TARGET   = bookstore

all: $(TARGET)

$(TARGET): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	-$(RM) $(TARGET) $(TARGET).exe

.PHONY: all run clean
