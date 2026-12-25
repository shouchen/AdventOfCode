#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <set>
#include <cassert>

std::map<int, std::vector<int>> adj;

auto get_unused_neighbor(int a, const std::set<int> &used)
{
    for (auto i : adj[a])
        if (used.find(i) == used.end())
            return i;

    return -1;
}

void rotate_grid(std::vector<std::vector<int>> &grid)
{
    const auto size = grid.size();

    for (const auto &row : grid)
        assert(row.size() == size);

    // Transpose the square matrix.
    for (auto row = 0; row < size; row++)
        for (auto col = row + 1; col < size; ++col)
            std::swap(grid[row][col], grid[col][row]);

    // Reverse each row to produce a clockwise rotation.
    for (auto &row : grid)
        std::reverse(row.begin(), row.end());
}

// Note: This returns x,y cartesian coordinates, not row,col
auto find_in_grid(const std::vector<std::vector<int>> &grid, int value)
{
    for (auto row = 0; row < grid.size(); ++row)
        for (auto col = 0; col < grid[row].size(); ++col)
            if (grid[row][col] == value)
                return std::make_pair(col, row);

    return std::make_pair(-1, -1);
}

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;
    auto n = 0, m = 0;
    auto dash = '-', comma = ',';
    std::pair<int, std::pair<int, int>> retval{ -1, {-1, -1 } };

    while (file >> line)
    {
        std::istringstream iss(line);
        iss >> n >> dash;

        while (iss >> m)
        {
            adj[n].push_back(m);
            adj[m].push_back(n);
            iss >> comma;
        }
    }

    std::vector<std::vector<int>> grid;
    std::set<int> used;

    // find arbitrary corner and walk the top edge (each has 3 adj, next corner has 2)
    auto curr = -1;
    for (auto i : adj)
        if (i.second.size() == 2)
        {
            curr = i.first;
            break;
        }

    // add corner
    grid.push_back(std::vector<int>());
    grid.back().push_back(curr);
    used.insert(curr);

    // walk the top edge - one will have 3 neighbors (next top edge) and one will have 4 neighbors (piece below), a neighbor with 2 is the next corner
    auto prev = -1;
    do
    {
        // set next to a neighbor that isn't curr again and that has < 4 neighbors itself
        auto next = -1;

        if (adj[adj[curr][0]].size() < 4 && adj[curr][0] != prev)
            next = adj[curr][0];
        else if (adj[adj[curr][1]].size() < 4 && adj[curr][1] != prev)
            next = adj[curr][1];
        else if (adj[adj[curr][2]].size() < 4 && adj[curr][2] != prev)
            next = adj[curr][2];

        prev = curr;
        curr = next;
        grid.back().push_back(curr);
        used.insert(curr);
    } while (adj[curr].size() > 2);

    // build each row from the row above it
    while (used.size() < adj.size())
    {
        std::vector<int> next_row;
        for (auto i : grid.back())
        {
            auto temp = get_unused_neighbor(i, used);
            next_row.push_back(temp);
            used.insert(temp);
        }
        grid.push_back(next_row);
    }

    auto part1 = grid[grid.size() / 2][grid[0].size() / 2];
    retval.first = part1;

    // for part two, check all 8 orientations of the grid to find the correct one
    const std::pair<int, int> ref1{ 47, 30 }, ref2{ 29, 59 }, ref3{ 56, 35 };

    for (auto i = 0; i < 2; i++)
    {
        for (auto j = 0; j < 4; j++)
        {
            auto loc1 = find_in_grid(grid, 1), loc2 = find_in_grid(grid, 2), loc3 = find_in_grid(grid, 3), loc2026 = find_in_grid(grid, 2026);

            // translate reference points so that ID 1 is in correct place
            auto x_offset = ref1.first - loc1.first, y_offset = ref1.second - loc1.second;
            loc1.first += x_offset,    loc1.second += y_offset;
            loc2.first += x_offset,    loc2.second += y_offset;
            loc3.first += x_offset,    loc3.second += y_offset;
            loc2026.first += x_offset, loc2026.second += y_offset;

            if (loc2 == ref2 && loc3 == ref3)
            {
                retval.second = loc2026;
                return retval;
            }

            rotate_grid(grid);
        }

        std::reverse(grid.begin(), grid.end());
    }

    return retval;
}

int main()
{
    auto ans = solve("input.txt");
    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second.first << "," << ans.second.second << std::endl;

    assert(ans.first == 827 && ans.second == std::make_pair(43, 36));
    return 0;
}
