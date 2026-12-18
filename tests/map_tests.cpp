#include "map.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>

namespace fs = std::filesystem;

class Fixture {
public:
    explicit Fixture(const std::string& text) {
        path_ = fs::temp_directory_path() / "tower_defense_map_test.txt";
        std::ofstream out(path_, std::ios::binary);
        out << text;
    }
    ~Fixture() { std::error_code ec; fs::remove(path_, ec); }
    std::string path() const { return path_.string(); }
private:
    fs::path path_;
};

void invalid(const std::string& data) {
    Fixture f(data);
    try {
        Map map(f.path());
        throw std::logic_error("Invalid map accepted");
    } catch (const std::runtime_error&) {
        // Map validation must reject invalid input.
    }
}

int walk(const Map& m) {
    auto pos = m.getStartPosition();
    std::set<std::pair<int,int>> visited;
    int steps = 0;
    while (pos != m.getFinishPosition()) {
        assert(visited.insert(pos).second);
        const auto next = m.getNextPosition(pos.first,pos.second,-1,-1);
        assert(m.isCellPath(next.first,next.second));
        assert(next != pos);
        pos = next;
        ++steps;
        assert(steps <= m.getWidth()*m.getHeight());
    }
    return steps;
}

int main() {
    // Deliberately small, original test maps (not existing game levels).
    {
        Fixture f("SOF\n---\n");
        Map m(f.path());
        assert(m.getWidth() == 3 && m.getHeight() == 2);
        assert(m.getCellType(1,1) == CellType::TOWERSPOT);
        assert(walk(m) == 2);
        assert(!m.isCellInGrid(-1,0));
        assert(!m.isCellInGrid(0,3));
        try {
            m.getCellType(-1,0);
            throw std::logic_error("Out of bounds cell accepted");
        } catch (const std::out_of_range&) {}
    }
    {
        Fixture f("SOO-\n-OOF\n----\n");
        Map m(f.path());
        assert(walk(m) == 4);
    }
    {
        Fixture f("SOF\r\n---\r\n");
        Map m(f.path());
        assert(walk(m) == 2);
    }
    invalid("");
    invalid("SOF\n--\n");
    invalid("SO?F\n");
    invalid("OOF\n");
    invalid("SOO\n");
    invalid("SSOF\n");
    invalid("S-F\n");
    invalid("SOFF\n");
    invalid("SOF\n\n---\n");
    std::cout << "All 12 map fixtures passed (routing, bounds, CRLF, invalid input).\n";
}
