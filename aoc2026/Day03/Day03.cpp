#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>

inline auto is_corner(const std::vector<std::string> &grid, int row, int col)
{
    return row >= 0 && row < grid.size() && col >= 0 && col < grid[row].size() && grid[row][col] == '#';
}

auto count_squares(const std::vector<std::string> &grid, auto r, auto c, bool allow_rotation)
{
    auto count = 0, max_row_skew = allow_rotation ? (int(grid.size()) - r - 1) : 0, rr = 0, cc = 0;

    if (is_corner(grid, r, c))
        for (auto i = 0; i <= max_row_skew; i++) // row skew
            for (auto j = 1; c + j < grid[r].size(); j++) // col skew
                if (is_corner(grid, r + i, c + j) && is_corner(grid, r + j, c - i) && is_corner(grid, r + i + j, c - i + j))
                    count++;

    return count;
}

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::vector<std::string> grid;
    std::string s;
    std::pair<int, int> retval;

    while (file >> s)
        grid.push_back(s);

    for (auto row = 0; row < grid.size() - 1; row++)
        for (auto col = 0; col < grid[row].size() - 1; col++)
        {
            retval.first += count_squares(grid, row, col, false);
            retval.second += count_squares(grid, row, col, true);
        }

    return retval;
}

int main()
{
    auto ans = solve("input.txt");

    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    assert(ans.first == 366);
    assert(ans.second == 1696);
}
