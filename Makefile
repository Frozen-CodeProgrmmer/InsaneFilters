# Compiler and flags
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Source and object files
SRCS = main.cpp helpers.cpp filters.cpp create_delete.cpp
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = InsaneFilters

# Default rule
all: $(TARGET)

# Link the executable 
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# Compile the source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Clean up
clean:
	rm -f $(TARGET) $(OBJS)

# Phony targets
.PHONY: all clean
