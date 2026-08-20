CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC = cKdTree.cpp cKdTreeItem.cpp cKdTreeNode.cpp main.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = kd

# Cross-platform clean handling
ifeq ($(OS),Windows_NT)
    # Fix paths to use backslashes on Windows for the native 'del' tool
    CLEAN_CMD = del /Q $(subst /,\,$(OBJ)) $(TARGET).exe 2>nul || exit 0
else
    CLEAN_CMD = rm -f $(OBJ) $(TARGET)
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	$(CLEAN_CMD)

run: all
	./$(TARGET)