#ifndef MAP_HPP
#define MAP_HPP

#include <vector>
#include <string>
#include <cmath>
#include <fstream>
#include <sstream>
#include <utility>
#include <limits>

using namespace std;

enum class CellType {
    START,
    FINISH,
    PATH,
    TOWERSPOT
};

class Map {
public:
    Map(const string& filePath);
    Map() = default;
    CellType getCellType(int x, int y) const;
    int getWidth() const;
    int getHeight() const;
    const pair<int, int>& getStartPosition() const;
    const pair<int, int>& getFinishPosition() const;
    pair<int, int> getNextPosition(int x, int y, int prevX, int prevY) const;
    bool isCellInGrid(int x, int y) const;
    bool isCellPath(int x, int y) const;
    bool isCellValid(int x, int y) const;
private:
    vector<vector<CellType>> grid;
    pair<int, int> startPosition;
    pair<int, int> finishPosition;
    int width;
    int height;
    void loadFromFile(const string& filePath);
    CellType convertToCellType(char cell) const;
};
#endif