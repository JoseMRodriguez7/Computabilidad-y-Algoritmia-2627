CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = dfa2grammar
OBJS = dfa2grammar.o grammar.o automata.o state.o alphabet.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o $(TARGET)