#include "map.hpp"
#include <array>
#include <fstream>
#include <queue>
#include <stdexcept>

namespace {
constexpr std::array<std::pair<int, int>, 4> directions{{{0,-1},{0,1},{-1,0},{1,0}}};
}

Map::Map(const std::string& filePath) {
    loadFromFile(filePath);
}

void Map::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file) {
        throw std::runtime_error("Cannot open map: " + filePath);
    }
    std::string line;
    int starts = 0, finishes = 0;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) throw std::runtime_error("Empty map row");
        if (grid.empty()) width = static_cast<int>(line.size());
        if (static_cast<int>(line.size()) != width)
            throw std::runtime_error("Map rows must have equal widths");

        const int row = static_cast<int>(grid.size());
        std::vector<CellType> cells;
        for (int col = 0; col < width; ++col) {
            const auto type = convertToCellType(line[col]);
            cells.push_back(type);
            if (type == CellType::START) {
                startPosition = {row, col};
                ++starts;
            } else if (type == CellType::FINISH) {
                finishPosition = {row, col};
                ++finishes;
            }
        }
        grid.push_back(std::move(cells));
    }
    height = static_cast<int>(grid.size());
    if (grid.empty() || starts != 1 || finishes != 1)
        throw std::runtime_error("Map must contain exactly one start and one finish");
    calculateDistances();
    if (distanceToFinish[startPosition.first][startPosition.second] == -1)
        throw std::runtime_error("No route connects start to finish");
}

void Map::calculateDistances() {
    distanceToFinish.assign(height, std::vector<int>(width, -1));
    std::queue<std::pair<int, int>> pending;
    pending.push(finishPosition);
    distanceToFinish[finishPosition.first][finishPosition.second] = 0;
    while (!pending.empty()) {
        const auto [row, col] = pending.front();
        pending.pop();
        for (const auto& [dr, dc] : directions) {
            const int nr = row + dr, nc = col + dc;
            if (isCellPath(nr, nc) && distanceToFinish[nr][nc] == -1) {
                distanceToFinish[nr][nc] = distanceToFinish[row][col] + 1;
                pending.push({nr, nc});
            }
        }
    }
}

CellType Map::getCellType(int row, int col) const {
    if (!isCellInGrid(row, col))
        throw std::out_of_range("Map cell is outside grid");
    return grid[row][col];
}

int Map::getWidth() const { return width; }
int Map::getHeight() const { return height; }

const std::pair<int, int>& Map::getStartPosition() const { return startPosition; }
const std::pair<int, int>& Map::getFinishPosition() const { return finishPosition; }

std::pair<int, int> Map::getNextPosition(int row, int col, int, int) const {
    if (!isCellPath(row, col)) throw std::out_of_range("Cell is not on a route");
    const int distance = distanceToFinish[row][col];
    if (distance < 0) throw std::runtime_error("Route cell cannot reach finish");
    if (distance == 0) return {row, col};
    for (const auto& [dr, dc] : directions) {
        const int nr = row + dr, nc = col + dc;
        if (isCellPath(nr, nc) && distanceToFinish[nr][nc] == distance - 1)
            return {nr, nc};
    }
    throw std::logic_error("Route distance invariant violated");
}

bool Map::isCellInGrid(int row, int col) const {
    return row >= 0 && row < height && col >= 0 && col < width;
}

bool Map::isCellPath(int row, int col) const {
    if (!isCellInGrid(row, col)) return false;
    const CellType cell = grid[row][col];
    return cell == CellType::PATH || cell == CellType::START || cell == CellType::FINISH;
}

bool Map::isCellValid(int row, int col) const { return isCellPath(row, col); }

CellType Map::convertToCellType(char cell) {
    switch (cell) {
        case 'S': return CellType::START;
        case 'F': return CellType::FINISH;
        case 'O': return CellType::PATH;
        case '-': return CellType::TOWERSPOT;
        default: throw std::runtime_error(std::string("Unrecognized map cell: ") + cell);
    }
}
