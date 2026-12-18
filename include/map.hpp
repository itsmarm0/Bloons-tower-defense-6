#ifndef MAP_HPP
#define MAP_HPP

#include <string>
#include <utility>
#include <vector>

// Coordinates are consistently (row, column), not screen (x, y).
enum class CellType { START, FINISH, PATH, TOWERSPOT };

class Map {
public:
    explicit Map(const std::string& filePath);
    Map() = default;

    CellType getCellType(int row, int col) const;
    int getWidth() const;
    int getHeight() const;
    const std::pair<int, int>& getStartPosition() const;
    const std::pair<int, int>& getFinishPosition() const;
    std::pair<int, int> getNextPosition(int row, int col, int prevRow, int prevCol) const;
    bool isCellInGrid(int row, int col) const;
    bool isCellPath(int row, int col) const;
    bool isCellValid(int row, int col) const;

private:
    std::vector<std::vector<CellType>> grid;
    std::vector<std::vector<int>> distanceToFinish;
    std::pair<int, int> startPosition{-1, -1};
    std::pair<int, int> finishPosition{-1, -1};
    int width = 0;
    int height = 0;
    void loadFromFile(const std::string& filePath);
    void calculateDistances();
    static CellType convertToCellType(char cell);
};

#endif
