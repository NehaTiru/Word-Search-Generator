#ifndef WORD_SEARCH_GAME_H
#define WORD_SEARCH_GAME_H

#include <vector>
#include <string>

class WordSearchGame {
private:
    int size;
    std::vector<std::vector<char>> grid;
    std::vector<std::string> wordList;
    std::vector<std::string> placedWords;

    // Direction vectors for word placement
    const int dx[8] = {1, 1, 0, -1, -1, -1, 0, 1};
    const int dy[8] = {0, 1, 1, 1, 0, -1, -1, -1};
    const std::string dirNames[8] = {"right", "down-right", "down", "down-left", 
                                    "left", "up-left", "up", "up-right"};

    // Helper methods
    bool canPlaceWordAt(const std::string& word, int row, int col, int dir);
    void placeWordAt(const std::string& word, int row, int col, int dir);
    void fillRandom();

public:
    // Constructor
    WordSearchGame(int gridSize, const std::vector<std::string>& words);
    
    // Game generation methods
    bool placeWord(const std::string& word);
    void generatePuzzle();
    
    // Display methods
    void printPuzzle();
    void printPuzzleWithSolution();
    
    // Game interaction methods
    void playGame();
    
    // Extra features
    void saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    int calculateDifficulty() const;
};

#endif // WORD_SEARCH_GAME_H