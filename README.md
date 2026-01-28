# Word Search Generator

## Project Overview

This Word Search Generator program creates interactive word search puzzles where words are hidden in various directions within a grid of letters. The program was developed as part of the COM S 327 Spring 2024 Programming Project 0, implementing all required functionality with additional features for enhanced user experience.

## Features

- **Customizable Grid Size**: Create word search puzzles from 1×1 up to 20×20
- **Multiple Word Placement Directions**: Words can be hidden in four directions as required (rightward, downward, diagonal down, diagonal up)
- **Random Word Placement**: Words are placed randomly throughout the grid
- **Interactive Gameplay**: Find hidden words and track your progress
- **Color-Coded Solutions**: View solutions with each word highlighted in a different color
- **Scoring System**: Earn points based on word length with bonus points for finding all words
- **Hint System**: Get hints when you're stuck
- **Save/Load Functionality**: Save puzzles and continue them later
- **Comprehensive Testing**: Includes test suite to verify all functionality

## Building the Program

To build the program, use the provided Makefile:

```bash
make
```

This will compile both the main program (`wordsearch`) and the test program (`test_puzzle`).

## Running the Program

### Command-Line Mode

Run the program with command-line arguments to directly create and play a puzzle:

```bash
./wordsearch [grid_size] [word1] [word2] [word3] ...
```

Example:
```bash
./wordsearch 10 COMPUTER ALGORITHM DATA VARIABLE
```

- `grid_size`: A positive integer between 1 and 20 (inclusive)
- `word1`, `word2`, etc.: Words to hide in the puzzle

### Interactive Menu Mode

Run the program without arguments to use the interactive menu:

```bash
./wordsearch
```

The menu provides the following options:
1. Create a new puzzle
2. Load a saved puzzle
3. Play the current puzzle
4. Save the current puzzle
5. Show puzzle solution
6. Exit

### Quick Examples

Create a sample puzzle with predefined words:
```bash
make sample
```

Create a puzzle using words from the provided word list:
```bash
make wordlist
```

Run the test suite:
```bash
make test
```

## Game Instructions

### Creating a Puzzle

1. Select option 1 from the main menu
2. Enter a grid size between 1 and 20
3. Choose to enter words manually or load from a file
4. If entering manually, specify how many words and enter each word
5. If loading from a file, enter the filename (each word should be on a separate line)

### Playing a Puzzle

1. Select option 3 from the main menu
2. The puzzle grid and word list will be displayed
3. Enter each word as you find it
4. Special commands during gameplay:
   - Type `hint` to get a hint about an unfound word
   - Type `show` to see the solution with colored highlighting
   - Type `quit` to exit the game

### Viewing the Solution

1. Select option 5 from the main menu
2. The solution will be displayed with each word highlighted in a different color
3. The direction and starting position of each word will be shown

### Saving and Loading Puzzles

1. To save: Select option 4 and enter a filename
2. To load: Select option 2 and enter the filename of a previously saved puzzle

## Scoring System

- 10 points for each letter in a found word
- 100 bonus points for finding all words
- Time tracking to challenge yourself to find words faster

## Project Structure

```
.
├── WordSearchGame.h       # Class declaration
├── WordSearchGame.cpp     # Implementation of game functionality
├── main.cpp               # Main program with menu interface
├── test_puzzle.cpp        # Test suite
├── Makefile               # Build instructions
├── wordlist.txt           # Sample word list
└── README.md              # This file
```

## Technical Details

### Word Placement Algorithm

Words are placed in the puzzle using the following steps:
1. Generate all possible positions and orientations for the word
2. Shuffle these possibilities randomly
3. Try each position until a valid placement is found
4. If no valid placement is found, report an error for that word

## Troubleshooting

- If the grid doesn't display properly, ensure your terminal supports ANSI color codes
- If a word cannot be placed, try reducing the grid size or using shorter words
- If loading a puzzle fails, check that the file exists and has the correct format

## Author Information

Name: Neha Tirunagiri
Course: COM S 327
Project: Programming Project 1.10/2 - Word Search Generator
