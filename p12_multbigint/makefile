CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic

TARGET = multbigint
OBJS = main.o bigint.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cc bigint.h
	$(CXX) $(CXXFLAGS) -c main.cc

bigint.o: bigint.cc bigint.h
	$(CXX) $(CXXFLAGS) -c bigint.cc

clean:
	rm -f $(OBJS) $(TARGET)