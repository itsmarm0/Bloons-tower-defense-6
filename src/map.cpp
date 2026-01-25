#include "map.hpp"

Map::Map(const string &filePath)
{
    loadFromFile(filePath);
}

void Map::loadFromFile(const string &filePath)
{
    ifstream file(filePath);
    string line;
    vector<vector<CellType>> cells;

    int rowNum = 0;
    while (getline(file, line))
    {
        vector<CellType> row;
        for (size_t columnOfRow = 0; columnOfRow < line.length(); columnOfRow++)
        {
            char cell = line[columnOfRow];
            CellType cellType = convertToCellType(cell);
            row.push_back(cellType);

            if (cellType == CellType::START)
            {
                startPosition = {rowNum, columnOfRow};
            }
            else if (cellType == CellType::FINISH)
            {
                finishPosition = {rowNum, columnOfRow};
            }
        }
        cells.push_back(row);
        rowNum++;
    }

    grid = cells;
    height = grid.size();
    if (grid.empty())
    {
        width = 0;
    }
    else
    {
        width = grid[0].size();
    }
    file.close();
}

CellType Map::getCellType(int x, int y) const
{
    if (isCellInGrid(x, y))
    {
        return grid[x][y];
    }
    return CellType::TOWERSPOT;
}

int Map::getWidth() const
{
    return width;
}

int Map::getHeight() const
{
    return height;
}

const pair<int, int> &Map::getStartPosition() const
{
    return startPosition;
}

const pair<int, int> &Map::getFinishPosition() const
{
    return finishPosition;
}

pair<int, int> Map::getNextPosition(int x, int y, int prevX, int prevY) const
{
    if (prevX >= 0 && prevY >= 0)
    {
        int directionOfX = x - prevX;
        int directionOfY = y - prevY;
        int nextX = x + directionOfX;
        int nextY = y + directionOfY;

        if (isCellValid(nextX, nextY))
        {
            return {nextX, nextY};
        }
    }

    const vector<pair<int, int>> possibleDirections = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (const auto &dir : possibleDirections)
    {
        int nextX = x + dir.first;
        int nextY = y + dir.second;
        if (nextX == prevX && nextY == prevY)
        {
            continue;
        }

        if (isCellValid(nextX, nextY))
        {
            return {nextX, nextY};
        }
    }

    return {x, y};
}

bool Map::isCellInGrid(int x, int y) const
{
    return x >= 0 && x < height && y >= 0 && y < width;
}

bool Map::isCellPath(int x, int y) const
{
    if (!isCellInGrid(x, y))
    {
        return false;
    }
    CellType type = grid[x][y];
    return type == CellType::PATH || type == CellType::FINISH || type == CellType::START;
}

bool Map::isCellValid(int x, int y) const
{
    return isCellInGrid(x, y) && isCellPath(x, y);
}

CellType Map::convertToCellType(char cell) const
{
    switch (cell)
    {
    case 'S':
        return CellType::START;
    case 'F':
        return CellType::FINISH;
    case 'O':
        return CellType::PATH;
    case '-':
    default:
        return CellType::TOWERSPOT;
    }
}
