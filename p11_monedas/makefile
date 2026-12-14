CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -O2
TARGET = monedas
OBJS = main.o cambio_monedas.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cc cambio_monedas.h
	$(CXX) $(CXXFLAGS) -c main.cc

cambio_monedas.o: cambio_monedas.cc cambio_monedas.h
	$(CXX) $(CXXFLAGS) -c cambio_monedas.cc

clean:
	rm -f $(OBJS) $(TARGET)