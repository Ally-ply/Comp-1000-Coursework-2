#ifndef Parser_H
#define Parser_H

#include <vector>
#include <string>

struct Cell {
    int cellY, cellX, northWall, eastWall, southWall, westWall, visited;
    std::string contains;
};

class SaveParser {
    public: 
        static std::string saveFilePath;
        static std::string userMapFile;
        std::string readFromSave();
        std::vector<Cell> readMapWallsFromSave(const std::string& userMapFile);
        void writeToSave();
        void createSaveFile();
        std::string findUserMapFile(const std::string& username);
        void generateNewMap(const std::string& username);
        void displayMap(const std::vector<Cell> cells);
    private:
        void printTopLine(std::vector<int> door);
        void printBottomLine(std::vector<int> door);
        void printMiddleLine(std::vector<int> eastDoor, std::vector<int> westDoor, std::vector<std::string> contains);
        void printCells(std::vector<int> nW, std::vector<int> eW, std::vector<int> sW, std::vector<int> wW, std::vector<std::string> contains);
};

#endif