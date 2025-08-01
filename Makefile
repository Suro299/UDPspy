CXX = g++
CXXFLAGS = -Wall -Wextra -O2
TARGET = udp_spy
SRC = main.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
