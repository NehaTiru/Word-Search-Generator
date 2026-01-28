

# Word Search Game Makefile

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

# Target executable names
TARGET = wordsearch
TEST_TARGET = test_puzzle

# Source files
SOURCES = WordSearchGame.cpp
MAIN_SOURCE = main.cpp
TEST_SOURCE = test_puzzle.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)
MAIN_OBJECT = $(MAIN_SOURCE:.cpp=.o)
TEST_OBJECT = $(TEST_SOURCE:.cpp=.o)

# Header files
HEADERS = WordSearchGame.h

# Default target
all: $(TARGET) $(TEST_TARGET)

# Link the main executable
$(TARGET): $(OBJECTS) $(MAIN_OBJECT)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) $(MAIN_OBJECT)

# Link the test executable
$(TEST_TARGET): $(OBJECTS) $(TEST_OBJECT)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(OBJECTS) $(TEST_OBJECT)

# Compile source files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJECTS) $(MAIN_OBJECT) $(TEST_OBJECT) $(TARGET) $(TEST_TARGET) *.wsv

# Run the program
run: $(TARGET)
	./$(TARGET)

# Run the test program
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Run with a sample puzzle (10x10 with sample words)
sample: $(TARGET)
	./$(TARGET) 10 PROGRAMMING COMPUTER SCIENCE ALGORITHM DATA

# Run with words from the wordlist.txt file (takes the first 5 words)
wordlist: $(TARGET)
	./$(TARGET) 10 `head -5 wordlist.txt`

# Create a zip file for submission
zip: clean
	mkdir -p submission
	cp -f WordSearchGame.h WordSearchGame.cpp main.cpp test_puzzle.cpp Makefile README.md wordlist.txt submission/
	cd submission && zip -r ../wordsearch_project.zip *
	rm -rf submission
	@echo "Created wordsearch_project.zip for submission"

# Install to user's bin directory
install: $(TARGET)
	mkdir -p $(HOME)/bin
	cp $(TARGET) $(HOME)/bin/
	@echo "Installed to $(HOME)/bin/$(TARGET)"

# Debugging info
debug:
	@echo "Sources: $(SOURCES)"
	@echo "Objects: $(OBJECTS)"
	@echo "Headers: $(HEADERS)"

.PHONY: all clean run test sample wordlist zip install debug