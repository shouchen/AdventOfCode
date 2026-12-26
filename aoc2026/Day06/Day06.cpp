#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <set>
#include <algorithm>
#include <cassert>

auto read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;
    auto n = 0, m = 0;
    auto dash_or_comma = '-';
    std::map<int, std::vector<int>> retval;

    while (file >> line)
    {
        std::istringstream iss(line);
        iss >> n;

        while (iss >> dash_or_comma >> m)
        {
            retval[n].push_back(m);
            retval[m].push_back(n);
        }
    }

    return retval;
}

auto find_in_grid(const std::vector<std::vector<int>> &grid, int value)
{
    for (auto y = 0; y < grid.size(); y++)
        for (auto x = 0; x < grid[y].size(); x++)
            if (grid[y][x] == value)
                return std::make_pair(x, y);

    return std::make_pair(-1, -1);
}

void rotate_grid(std::vector<std::vector<int>> &grid)
{
    const auto size = grid.size();

    // Transpose the square matrix.
    for (auto y = 0; y < size; y++)
        for (auto x = y + 1; x < size; ++x)
            std::swap(grid[y][x], grid[x][y]);

    // Reverse each row to produce a clockwise rotation.
    for (auto &y : grid)
        std::reverse(y.begin(), y.end());
}

auto orient_and_translate_grid_and_find_target(std::vector<std::vector<int>> grid, int target)
{
    const std::pair<int, int> ref1{ 47, 30 }, ref2{ 29, 59 }, ref3{ 56, 35 };

    // Must check up to 8 orientations to find the correct one
    for (auto i = 0; i < 2; i++)
    {
        for (auto j = 0; j < 4; j++)
        {
            auto loc1 = find_in_grid(grid, 1), loc2 = find_in_grid(grid, 2), loc3 = find_in_grid(grid, 3);
            auto x_offset = ref1.first - loc1.first, y_offset = ref1.second - loc1.second;

            // also translate reference points to put ID 1 in its correct place
            loc2.first += x_offset, loc2.second += y_offset;
            loc3.first += x_offset, loc3.second += y_offset;

            if (loc2 == ref2 && loc3 == ref3)
            {
                auto target_loc = find_in_grid(grid, target);
                return std::make_pair(target_loc.first + x_offset, target_loc.second + y_offset );
            }

            rotate_grid(grid);
        }

        std::reverse(grid.begin(), grid.end());
    }

    return std::make_pair(-1, -1);
}

auto solve(const std::string &filename)
{
    std::vector<std::vector<int>> grid;
    std::set<int> used;

    auto adj = read_data(filename);

    // pick an arbitrary corner as top left (IDs with exactly 2 neighbors are the corners)
    auto n = std::find_if(adj.begin(), adj.end(), [](const auto &p){ return p.second.size() == 2; })->first;

    grid.push_back(std::vector<int>());
    grid.back().push_back(n);
    used.insert(n);

    // walk rest of the top row
    do
    {
        n = *std::find_if(adj[n].begin(), adj[n].end(),
            [&adj, &used](const auto &p) { return adj[p].size() < 4 && used.find(p) == used.end(); });
        grid.back().push_back(n);
        used.insert(n);
    } while (adj[n].size() > 2);

    // build each subsequent row by looking at the finished row above it
    while (used.size() < adj.size())
    {
        std::vector<int> next_row;
        for (auto i : grid.back())
        {
            auto n = *std::find_if(adj[i].begin(), adj[i].end(), [&used](const auto &p) { return used.find(p) == used.end(); });
            next_row.push_back(n);
            used.insert(n);
        }
        grid.push_back(next_row);
    }

    std::ostringstream oss;
    auto part2 = orient_and_translate_grid_and_find_target(grid, 2026);
    oss << part2.first << ',' << part2.second;

    return std::make_pair(grid[grid.size() / 2][grid[0].size() / 2], oss.str());
}

int main()
{
    auto ans = solve("input.txt");
    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    assert(ans.first == 827);
    assert(ans.second == "43,36");
    return 0;
}
