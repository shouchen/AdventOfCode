#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <cassert>

using Grid = std::vector<std::string>;

Grid grid;

auto min_cost_to_shelter(const Grid &grid, int row, int col)
{
    struct State
    {
        int row, col, len;
        std::set<std::pair<int, int>> visited;
    };

    std::set<std::pair<int, int>> vv;
    vv.insert({ row, col });

    std::queue<State> q;
    q.push({ row, col, 0, vv});

    while (!q.empty())
    {
        row = q.front().row, col = q.front().col;
        auto len = q.front().len;
        auto v = q.front().visited;
        q.pop();

        if (grid[row][col] == 'S')
            return len;

        v.insert({ row, col });

        if (grid[row - 1][col] != '#' && v.find({ row - 1, col}) == v.end())
            q.push({ row - 1, col, len + 1, v});
        if (grid[row + 1][col] != '#' && v.find({ row + 1, col }) == v.end())
            q.push({ row + 1, col, len + 1, v });
        if (grid[row][col - 1] != '#' && v.find({ row, col - 1 }) == v.end())
            q.push({ row, col - 1, len + 1, v});
        if (grid[row][col + 1] != '#' && v.find({ row, col + 1 }) == v.end())
            q.push({ row, col + 1, len + 1, v});
    }

    return -1;
}

auto process_grid(std::ifstream &file)
{
    Grid grid;
    std::string line;
    unsigned cost = 0;

    while (std::getline(file, line) && line.length())
        grid.push_back(line);

    for (auto row = 0; row < grid.size(); row++)
        for (auto col = 0; col < grid[row].size(); col++)
            if (grid[row][col] == '@')
                cost += min_cost_to_shelter(grid, row, col);

    return cost;
}

auto do_part1(const std::string &filename)
{
    std::ifstream file("input.txt");
    auto product = 1ULL;

    for (int i = 0; i < 5; i++) // NOTE: EXAMPLE is 3, DATA FILE Is 5 - GENERALIZE
        product *= process_grid(file);

    return product;
}

auto do_part2()
{
    // Observe:
    // - Robots all start in top row, and all shelters are in bottom row
    // - Robot and shelter are isolated and never interfere with each other
    // - Probably need A* approach

    return 0;
}

int main()
{
    auto part1 = do_part1("input.txt");
    std::cout << "Part One: " << part1 << std::endl; // 

    //auto part2 = do_part2();
    //std::cout << "Part Two: " << part2 << std::endl; // 

    assert(part1 == 27845836800);
    //assert(part2 == );
    return 0;
}
