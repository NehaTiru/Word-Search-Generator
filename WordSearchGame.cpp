#include "WordSearchGame.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cctype>
#include <random>

WordSearchGame::WordSearchGame(int gridSize, const std::vector<std::string>& words) {
    // Input validation
    size = (gridSize > 0 && gridSize <= 20) ? gridSize : 10;
    
    // Initialize grid with empty spaces
    grid.resize(size, std::vector<char>(size, ' '));
    
    // Verify grid dimensions
    std::cout << "Creating grid with dimensions: " << size << "x" << size << std::endl;
    if (grid.size() != static_cast<size_t>(size) || grid[0].size() != static_cast<size_t>(size)) {
        std::cout << "Warning: Grid dimensions mismatch. Actual size: " << 
                     grid.size() << "x" << (grid.size() > 0 ? grid[0].size() : 0) << std::endl;
        
        // Re-initialize grid to ensure correct dimensions
        grid.clear();
        grid.resize(size, std::vector<char>(size, ' '));
    }
    
    // Store and prepare word list
    for (const auto& word : words) {
        if (static_cast<int>(word.length()) <= size) {
            std::string uppercaseWord = word;
            std::transform(uppercaseWord.begin(), uppercaseWord.end(), 
                          uppercaseWord.begin(), ::toupper);
            wordList.push_back(uppercaseWord);
        } else {
            std::cout << "Warning: Word '" << word << "' is too long and will be skipped." << std::endl;
        }
    }
}

bool WordSearchGame::placeWord(const std::string& word) {
    // Create a list of all possible positions and directions
    std::vector<std::pair<std::pair<int, int>, int>> positions;
    
    for (int dir = 0; dir < 8; dir++) {
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                // Check if word fits in this direction
                int endRow = row + dy[dir] * (word.length() - 1);
                int endCol = col + dx[dir] * (word.length() - 1);
                
                if (endRow >= 0 && endRow < size && 
                    endCol >= 0 && endCol < size) {
                    positions.push_back({{row, col}, dir});
                }
            }
        }
    }
    
    // Shuffle positions for randomness
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(positions.begin(), positions.end(), g);
    
    // Try each position
    for (const auto& pos : positions) {
        int row = pos.first.first;
        int col = pos.first.second;
        int dir = pos.second;
        
        if (canPlaceWordAt(word, row, col, dir)) {
            placeWordAt(word, row, col, dir);
            placedWords.push_back(word);
            return true;
        }
    }
    
    return false;
}

bool WordSearchGame::canPlaceWordAt(const std::string& word, int row, int col, int dir) {
    for (size_t i = 0; i < word.length(); i++) {
        int r = row + dy[dir] * i;
        int c = col + dx[dir] * i;
        
        if (grid[r][c] != ' ' && grid[r][c] != word[i]) {
            return false;
        }
    }
    return true;
}

void WordSearchGame::placeWordAt(const std::string& word, int row, int col, int dir) {
    for (size_t i = 0; i < word.length(); i++) {
        int r = row + dy[dir] * i;
        int c = col + dx[dir] * i;
        grid[r][c] = word[i];
    }
}

void WordSearchGame::fillRandom() {
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    // First, check all cells and ensure there are no empty spaces
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == ' ') {
                grid[i][j] = alphabet[rand() % alphabet.length()];
            }
        }
    }
    
    // Double-check - log the grid to ensure it's filled
    std::cout << "Grid filled with random letters." << std::endl;
    
    // Debug: print the grid size for verification
    // std::cout << "Grid dimensions: " << size << "x" << size << std::endl;
}

void WordSearchGame::generatePuzzle() {
    // Clear the grid and placedWords before generating a new puzzle
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j] = ' ';
        }
    }
    placedWords.clear();
    
    // Try to place each word
    for (const auto& word : wordList) {
        if (!placeWord(word)) {
            std::cout << "Error: Could not place word '" << word << "' in the puzzle." << std::endl;
            return;
        }
    }
    
    // Fill empty spaces with random letters
    fillRandom();
    
    // Verify that all cells are filled (don't print messages here)
    bool allFilled = true;
    for (int i = 0; i < size && allFilled; i++) {
        for (int j = 0; j < size && allFilled; j++) {
            if (grid[i][j] == ' ') {
                allFilled = false;
                const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                grid[i][j] = alphabet[rand() % alphabet.length()];
            }
        }
    }
    
    std::cout << "Puzzle generated successfully with " << placedWords.size() << " words." << std::endl;
}

void WordSearchGame::printPuzzle() {
    // Print the grid with column headers
    std::cout << "\nWord Search Puzzle (" << size << "x" << size << "):" << std::endl;
    
    // Print column numbers
    std::cout << "   ";
    for (int j = 0; j < size; j++) {
        std::cout << j % 10 << " ";
    }
    std::cout << std::endl;
    
    // Print separator line
    std::cout << "  +";
    for (int j = 0; j < size; j++) {
        std::cout << "--";
    }
    std::cout << "+" << std::endl;
    
    // Check for and fix empty cells before displaying
    bool emptyFound = false;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If a cell is empty, fill it with a random letter
            if (grid[i][j] == ' ') {
                const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                grid[i][j] = alphabet[rand() % alphabet.length()];
                emptyFound = true;
            }
        }
    }
    
    // Print the grid with row numbers
    for (int i = 0; i < size; i++) {
        std::cout << i % 10 << " |";
        for (int j = 0; j < size; j++) {
            std::cout << grid[i][j] << " ";
        }
        std::cout << "|" << std::endl;
    }
    
    // Print separator line
    std::cout << "  +";
    for (int j = 0; j < size; j++) {
        std::cout << "--";
    }
    std::cout << "+" << std::endl;
    
    // Print warning about empty cells after the grid if any were found
    if (emptyFound) {
        std::cout << "\nNote: Some empty cells were found and filled with random letters." << std::endl;
    }
    
    // Print the word list
    std::cout << "\nWords to find (" << placedWords.size() << "):" << std::endl;
    int cols = 3; // Number of columns for word list display
    int col_width = 15; // Width of each column
    
    for (size_t i = 0; i < placedWords.size(); i++) {
        std::cout.width(col_width);
        std::cout << std::left << placedWords[i];
        
        if ((i + 1) % cols == 0 || i == placedWords.size() - 1) {
            std::cout << std::endl;
        }
    }
    std::cout << std::endl;
}

void WordSearchGame::printPuzzleWithSolution() {
    // Define a struct to store word position and direction information
    struct WordPosition {
        std::string word;
        int startRow;
        int startCol;
        int direction;
    };
    
    // Map to store the color for each cell
    std::vector<std::vector<int>> colorGrid(size, std::vector<int>(size, -1));
    std::vector<WordPosition> wordPositions;
    
    // Define ANSI color codes for backgrounds (using 6 distinct colors)
    const std::vector<std::string> BACKGROUND_COLORS = {
        "\033[41m",  // Red
        "\033[42m",  // Green
        "\033[43m",  // Yellow
        "\033[44m",  // Blue
        "\033[45m",  // Magenta
        "\033[46m",  // Cyan
        "\033[47m",  // White
        "\033[100m", // Bright Black
        "\033[101m", // Bright Red
        "\033[102m", // Bright Green
        "\033[103m", // Bright Yellow
        "\033[104m", // Bright Blue
        "\033[105m", // Bright Magenta
        "\033[106m"  // Bright Cyan
    };
    
    const std::string WHITE_TEXT = "\033[97m"; // Bright white text
    const std::string BLACK_TEXT = "\033[30m"; // Black text (for light backgrounds)
    const std::string BOLD = "\033[1m";        // Bold text
    const std::string RESET = "\033[0m";       // Reset all formatting
    
    // Find all word positions and mark their cells with unique color indices
    int colorIndex = 0;
    for (const auto& word : placedWords) {
        bool wordPlaced = false;
        
        // Find the word's position in the grid
        for (int dir = 0; dir < 8 && !wordPlaced; dir++) {
            for (int row = 0; row < size && !wordPlaced; row++) {
                for (int col = 0; col < size && !wordPlaced; col++) {
                    // Check if word starts here in this direction
                    bool found = true;
                    for (size_t i = 0; i < word.length() && found; i++) {
                        int r = row + dy[dir] * i;
                        int c = col + dx[dir] * i;
                        
                        if (r < 0 || r >= size || c < 0 || c >= size ||
                            grid[r][c] != word[i]) {
                            found = false;
                        }
                    }
                    
                    if (found) {
                        // Store the word position info
                        wordPositions.push_back({word, row, col, dir});
                        
                        // Mark the word in the color grid with a unique color index
                        for (size_t i = 0; i < word.length(); i++) {
                            int r = row + dy[dir] * i;
                            int c = col + dx[dir] * i;
                            // If cell already has a color (word overlap), keep the existing color
                            if (colorGrid[r][c] == -1) {
                                colorGrid[r][c] = colorIndex;
                            }
                        }
                        
                        wordPlaced = true;
                        colorIndex = (colorIndex + 1) % BACKGROUND_COLORS.size();
                    }
                }
            }
        }
    }
    
    // Print column numbers
    std::cout << "\nPuzzle Solution:" << std::endl;
    std::cout << "   ";
    for (int j = 0; j < size; j++) {
        std::cout << j % 10 << " ";
    }
    std::cout << std::endl;
    
    // Print separator line
    std::cout << "  +";
    for (int j = 0; j < size; j++) {
        std::cout << "--";
    }
    std::cout << "+" << std::endl;
    
    // Print the grid with multi-colored solution highlights
    for (int i = 0; i < size; i++) {
        std::cout << i % 10 << " |";
        for (int j = 0; j < size; j++) {
            if (colorGrid[i][j] >= 0) {
                // Choose text color based on background brightness
                std::string textColor = WHITE_TEXT;
                if (colorGrid[i][j] == 2 || colorGrid[i][j] == 3 || colorGrid[i][j] == 6 || 
                    colorGrid[i][j] == 10 || colorGrid[i][j] == 11) {
                    textColor = BLACK_TEXT; // Use black text on light backgrounds
                }
                
                // Highlight with appropriate color
                std::cout << BACKGROUND_COLORS[colorGrid[i][j]] << textColor << BOLD 
                          << grid[i][j] << RESET << " ";
            } else {
                std::cout << grid[i][j] << " ";
            }
        }
        std::cout << "|" << std::endl;
    }
    
    // Print separator line
    std::cout << "  +";
    for (int j = 0; j < size; j++) {
        std::cout << "--";
    }
    std::cout << "+" << std::endl;
    
    // Print the color legend
    std::cout << "\nColor Legend:" << std::endl;
    for (size_t i = 0; i < wordPositions.size(); i++) {
        const int colorIdx = i % BACKGROUND_COLORS.size();
        std::string textColor = WHITE_TEXT;
        if (colorIdx == 2 || colorIdx == 3 || colorIdx == 6 || 
            colorIdx == 10 || colorIdx == 11) {
            textColor = BLACK_TEXT;
        }
        
        std::cout << BACKGROUND_COLORS[colorIdx] << textColor << BOLD 
                  << " " << wordPositions[i].word << " " << RESET;
        
        // Add newline every 4 words
        if ((i + 1) % 4 == 0 || i == wordPositions.size() - 1) {
            std::cout << std::endl;
        } else {
            std::cout << "  ";
        }
    }
    
    // Print the word list with directions
    std::cout << "\nWord list with directions:" << std::endl;
    for (const auto& wp : wordPositions) {
        std::cout << "  " << wp.word << ": starts at (" << wp.startRow << "," << wp.startCol 
                  << "), goes " << dirNames[wp.direction] << std::endl;
    }
}

void WordSearchGame::playGame() {
    printPuzzle();
    std::vector<std::string> foundWords;
    int score = 0;
    std::time_t startTime = std::time(nullptr);
    
    while (foundWords.size() < placedWords.size()) {
        std::string guess;
        std::cout << "\nEnter a word you found (or 'quit' to exit, 'hint' for a hint, 'show' for solution): ";
        std::cin >> guess;
        
        // Convert guess to uppercase for comparison
        std::transform(guess.begin(), guess.end(), guess.begin(), ::toupper);
        
        if (guess == "QUIT") {
            break;
        } else if (guess == "HINT") {
            // Give a hint for a random unfound word
            std::vector<std::string> unfoundWords;
            for (const auto& word : placedWords) {
                if (std::find(foundWords.begin(), foundWords.end(), word) == foundWords.end()) {
                    unfoundWords.push_back(word);
                }
            }
            
            if (!unfoundWords.empty()) {
                int index = rand() % unfoundWords.size();
                std::string hintWord = unfoundWords[index];
                std::cout << "Hint: Look for a " << hintWord.length() 
                          << "-letter word starting with '" << hintWord[0] << "'." << std::endl;
            }
            continue;
        } else if (guess == "SHOW") {
            printPuzzleWithSolution();
            continue;
        }
        
        // Check if the word is in the list and not already found
        auto it = std::find(placedWords.begin(), placedWords.end(), guess);
        auto found_it = std::find(foundWords.begin(), foundWords.end(), guess);
        
        if (it != placedWords.end() && found_it == foundWords.end()) {
            // Award points based on word length
            int wordPoints = guess.length() * 10;
            score += wordPoints;
            
            std::cout << "Correct! You found '" << guess << "'! +" << wordPoints << " points" << std::endl;
            foundWords.push_back(guess);
            std::cout << "Words found: " << foundWords.size() << "/" << placedWords.size() 
                      << " | Score: " << score << std::endl;
        } else if (found_it != foundWords.end()) {
            std::cout << "You already found that word!" << std::endl;
        } else {
            std::cout << "Sorry, that word is not in the puzzle." << std::endl;
        }
    }
    
    // Calculate elapsed time
    std::time_t endTime = std::time(nullptr);
    int elapsedSeconds = static_cast<int>(endTime - startTime);
    
    if (foundWords.size() == placedWords.size()) {
        // Bonus points for finding all words
        int bonusPoints = 100;
        score += bonusPoints;
        
        std::cout << "\nCongratulations! You found all the words!" << std::endl;
        std::cout << "Time taken: " << elapsedSeconds / 60 << " minutes, " 
                  << elapsedSeconds % 60 << " seconds." << std::endl;
        std::cout << "Final score: " << score << " (including " << bonusPoints << " bonus points)" << std::endl;
    } else {
        std::cout << "\nGame over. You found " << foundWords.size() << " out of " 
                  << placedWords.size() << " words." << std::endl;
        std::cout << "Time taken: " << elapsedSeconds / 60 << " minutes, " 
                  << elapsedSeconds % 60 << " seconds." << std::endl;
        std::cout << "Final score: " << score << std::endl;
    }
    
    // Show solution
    std::cout << "\nWould you like to see the solution? (y/n): ";
    char choice;
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        printPuzzleWithSolution();
    }
}

void WordSearchGame::saveToFile(const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "Error: Could not open file " << filename << " for writing." << std::endl;
        return;
    }
    
    // Write grid size
    outFile << size << std::endl;
    
    // Write grid
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            outFile << grid[i][j];
        }
        outFile << std::endl;
    }
    
    // Write word list
    outFile << placedWords.size() << std::endl;
    for (const auto& word : placedWords) {
        outFile << word << std::endl;
    }
    
    outFile.close();
    std::cout << "Game saved to " << filename << std::endl;
}

bool WordSearchGame::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "Error: Could not open file " << filename << " for reading." << std::endl;
        return false;
    }
    
    // Read grid size
    inFile >> size;
    inFile.ignore(); // Ignore newline after size
    
    // Reset and resize grid
    grid.clear();
    grid.resize(size, std::vector<char>(size));
    
    // Read grid
    for (int i = 0; i < size; i++) {
        std::string line;
        std::getline(inFile, line);
        for (int j = 0; j < size && j < static_cast<int>(line.length()); j++) {
            grid[i][j] = line[j];
        }
    }
    
    // Read word list
    int wordCount;
    inFile >> wordCount;
    inFile.ignore(); // Ignore newline after count
    
    placedWords.clear();
    for (int i = 0; i < wordCount; i++) {
        std::string word;
        std::getline(inFile, word);
        placedWords.push_back(word);
    }
    
    inFile.close();
    std::cout << "Game loaded from " << filename << std::endl;
    return true;
}

int WordSearchGame::calculateDifficulty() const {
    // Calculate a difficulty score based on:
    // 1. Grid size
    // 2. Number of words
    // 3. Average word length
    // 4. Overlap density
    
    int difficulty = 0;
    
    // Grid size factor (larger grid = harder)
    difficulty += size * 5;
    
    // Word count factor
    difficulty += placedWords.size() * 10;
    
    // Word length factor
    double avgWordLength = 0;
    for (const auto& word : placedWords) {
        avgWordLength += word.length();
    }
    if (!placedWords.empty()) {
        avgWordLength /= placedWords.size();
        difficulty += static_cast<int>(avgWordLength * 3);
    }
    
    // Map to a 1-10 scale
    difficulty = std::max(1, std::min(10, difficulty / 20));
    
    return difficulty;
}