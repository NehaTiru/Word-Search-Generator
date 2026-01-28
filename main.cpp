
#include "WordSearchGame.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <limits>

void displayMenu() {
    std::cout << "\n========== WORD SEARCH GAME ==========\n";
    std::cout << "1. Create a new puzzle\n";
    std::cout << "2. Load a saved puzzle\n";
    std::cout << "3. Play the current puzzle\n";
    std::cout << "4. Save the current puzzle\n";
    std::cout << "5. Show puzzle solution\n";
    std::cout << "6. Exit\n";
    std::cout << "======================================\n";
    std::cout << "Enter your choice (1-6): ";
}

std::vector<std::string> loadWordsFromFile(const std::string& filename) {
    std::vector<std::string> words;
    std::ifstream inFile(filename);
    
    if (!inFile) {
        std::cout << "Error: Could not open file " << filename << std::endl;
        return words;
    }
    
    std::string word;
    while (std::getline(inFile, word)) {
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    
    inFile.close();
    return words;
}

int main(int argc, char* argv[]) {
    // Seed random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    int gridSize = 0;
    std::vector<std::string> words;
    WordSearchGame* game = nullptr;
    bool hasGame = false;
    
    // Check if command line arguments are provided
    if (argc >= 3) {
        // Parse grid size
        gridSize = std::atoi(argv[1]);
        
        // Parse word list from command line
        for (int i = 2; i < argc; i++) {
            words.push_back(argv[i]);
        }
        
        // Create and generate puzzle
        game = new WordSearchGame(gridSize, words);
        game->generatePuzzle();
        hasGame = true;
        
        // Play the game directly if launched with command line arguments
        game->playGame();
        delete game;
        return 0;
    }
    
    // Interactive menu-driven mode
    int choice = 0;
    
    do {
        displayMenu();
        
        // Fix: Clear any previous failed input state and discard invalid input
        if (!(std::cin >> choice)) {
            std::cin.clear(); // Clear the error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
            std::cout << "Invalid choice. Please enter a number between 1 and 6." << std::endl;
            continue;
        }
        
        // Ignore any remaining characters in the input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: { // Create a new puzzle
                if (hasGame) {
                    delete game;
                    hasGame = false;
                }
                
                std::cout << "Enter grid size (1-20): ";
                if (!(std::cin >> gridSize)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Using default size 10." << std::endl;
                    gridSize = 10;
                } else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                
                int wordSource;
                std::cout << "Load words from:\n";
                std::cout << "1. Manual entry\n";
                std::cout << "2. File\n";
                std::cout << "Enter choice (1-2): ";
                if (!(std::cin >> wordSource) || (wordSource != 1 && wordSource != 2)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Using manual entry." << std::endl;
                    wordSource = 1;
                } else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                
                words.clear();
                
                if (wordSource == 1) {
                    int wordCount;
                    std::cout << "How many words do you want to enter? ";
                    if (!(std::cin >> wordCount)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Invalid input. Using 3 words." << std::endl;
                        wordCount = 3;
                    } else {
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    }
                    
                    std::cout << "Enter " << wordCount << " words (press Enter after each word):\n";
                    
                    for (int i = 0; i < wordCount; i++) {
                        std::string word;
                        std::cout << i + 1 << ": ";
                        std::getline(std::cin, word);
                        if (!word.empty()) {
                            words.push_back(word);
                        }
                    }
                } else if (wordSource == 2) {
                    std::string filename;
                    std::cout << "Enter the word list filename: ";
                    std::getline(std::cin, filename);
                    
                    words = loadWordsFromFile(filename);
                    std::cout << "Loaded " << words.size() << " words from " << filename << std::endl;
                }
                
                if (!words.empty()) {
                    game = new WordSearchGame(gridSize, words);
                    game->generatePuzzle();
                    hasGame = true;
                } else {
                    std::cout << "No words provided. Puzzle creation canceled." << std::endl;
                }
                break;
            }
            case 2: { // Load a saved puzzle
                if (hasGame) {
                    delete game;
                }
                
                std::string filename;
                std::cout << "Enter the filename to load: ";
                std::getline(std::cin, filename);
                
                game = new WordSearchGame(10, std::vector<std::string>());
                if (game->loadFromFile(filename)) {
                    hasGame = true;
                } else {
                    delete game;
                    game = nullptr;
                    hasGame = false;
                }
                break;
            }
            case 3: { // Play the current puzzle
                if (hasGame) {
                    game->playGame();
                } else {
                    std::cout << "No puzzle loaded. Create or load a puzzle first." << std::endl;
                }
                break;
            }
            case 4: { // Save the current puzzle
                if (hasGame) {
                    std::string filename;
                    std::cout << "Enter the filename to save: ";
                    std::getline(std::cin, filename);
                    game->saveToFile(filename);
                } else {
                    std::cout << "No puzzle loaded. Create or load a puzzle first." << std::endl;
                }
                break;
            }
            case 5: { // Show puzzle solution
                if (hasGame) {
                    game->printPuzzleWithSolution();
                } else {
                    std::cout << "No puzzle loaded. Create or load a puzzle first." << std::endl;
                }
                break;
            }
            case 6: { // Exit
                std::cout << "Thanks for playing! Goodbye." << std::endl;
                break;
            }
            default: {
                std::cout << "Invalid choice. Please enter a number between 1 and 6." << std::endl;
                break;
            }
        }
        
    } while (choice != 6);
    
    // Clean up
    if (hasGame) {
        delete game;
    }
    
    return 0;
}