#include "parser.h"
#include <cstdlib>

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
using namespace std;

string SaveParser::saveFilePath;
string SaveParser::userMapFile;

string SaveParser::readFromSave() {
    ifstream save(saveFilePath);
    if (!save.is_open()) {
        cerr << "Failed to open save file" << endl;
        exit(1);
    }
    save.close();
    return "";
}

vector<Cell> SaveParser::readMapWallsFromSave(const string& userMapFile) {
    vector<Cell> c;
    string line;
    ifstream save(userMapFile);
    if (!save.is_open()) {
        cerr << "Failed to open save file" << endl;
        exit(1);
    }
    getline(save, line); //discard header line
    while (getline(save, line)) {
        
        istringstream ss(line);
        string temp, contains;

        //Put the values of csv file into Cell struct
        getline(ss, temp, ',');
        int y = stoi(temp);
        getline(ss, temp, ',');
        int x = stoi(temp);
        getline(ss, temp, ',');
        int n = stoi(temp);
        getline(ss, temp, ',');
        int e = stoi(temp);
        getline(ss, temp, ',');
        int s = stoi(temp);
        getline(ss, temp, ',');
        int w = stoi(temp);
        getline(ss, contains, ',');
        getline(ss, temp, ',');
        int v = stoi(temp);
        Cell cell{y, x, n, e, s, w, v, contains};
        
        //Put all 24 cell structs into Cell vector C
        c.push_back(cell);
    }
    return c;
}

void SaveParser::createSaveFile() {
    ofstream save(saveFilePath);
    if (save.is_open()) {
        cout << "File created successfuly" << endl;
        save.close();
    } else {
        cerr << "Failed to open file" << endl;
        exit(1);
    }
}

string SaveParser::findUserMapFile(const string& username) {
    userMapFile = username + "_map.csv";
    return userMapFile;
}

void SaveParser::generateNewMap(const string& username) {
    ofstream newFile(findUserMapFile(username));
    if (!newFile.is_open()) {
        cerr << "Failed to open new file" << endl;
        exit(1);
    }
    newFile << "tileNumberY(0-4), tileNumberX(0-4), northWall(0-1), eastWall, southWall, westWall, contains(0-3), explored(0-1)";
    int n, e, s, w;
    for (int i = 0; i <= 4; i++) {
        for (int j = 0; j <= 4; j++) {
            n = e = s = w = 0;
            newFile << '\n' << i << ',' << j << ',';
            if (i == 0) {
                n = 1;
            }
            if (i == 4) {
                s = 1;
            }
            if (j == 0) {
                w = 1;
            }
            if (j == 4) {
                e = 1;
            }
            newFile << n << ',' << e << ',' << s << ',' << w << ',';
            newFile << "nothing,0";
        }
    }
}

void SaveParser::printTopLine(vector<int> door) {
    for (int d : door) {
        if (d == 1) {
            cout << "┌───────────┐";
        } else {
            cout << "┌────   ────┐";
        }
    }
}

void SaveParser::printBottomLine(vector<int> door) {
    for (int d : door) {
        if (d == 1) {
            cout << "└───────────┘";
        } else {
            cout << "└────   ────┘";
    }
    }
}

void SaveParser::printMiddleLine(vector<int> eastDoor, vector<int> westDoor, vector<string> contains) {
    for (int i = 0; i <= 4; i++) {
        if (westDoor[i] == 1) {
            cout << "|     ";
        } else {
            cout << "      ";
        }
        if (contains[i] == "nothing") {
            cout << " ";
        }
        if (eastDoor[i] == 1) {
            cout << "     |";
        } else {
            cout << "      ";
        }
    }
}

void SaveParser::printCells(vector<int> nW, vector<int> eW, vector<int> sW, vector<int> wW, vector<std::string> contains) {
    printTopLine(nW);
    cout << endl;
    cout << "|           ||           ||           ||           ||           |" << endl;
    printMiddleLine(eW, wW, contains);
    cout << endl;
    cout << "|           ||           ||           ||           ||           |" << endl;
    printBottomLine(sW);
}

void SaveParser::displayMap(vector<Cell> cells) {
    vector<string> contains;
    vector<int> northWall;
    vector<int> eastWall;
    vector<int> southWall;
    vector<int> westWall;
    for (Cell cell : cells) {
        northWall.push_back(cell.northWall);
        eastWall.push_back(cell.eastWall);
        southWall.push_back(cell.southWall);
        westWall.push_back(cell.westWall);
        contains.push_back(cell.contains);
        
        if (cell.cellX == 4) {
            printCells(northWall, eastWall, southWall, westWall, contains);
            cout << endl;
            vector<int>().swap(northWall);
            vector<int>().swap(eastWall);
            vector<int>().swap(southWall);
            vector<int>().swap(westWall);
            vector<string>().swap(contains);
        }
    }
}