#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <cassert>

auto count_squares1(std::vector<std::string> &grid, auto r, auto c)
{
    if (grid[r][c] != '#')
        return 0;

    auto count = 0;

    for (auto i = 1; i < grid[r].size() - c; i++)
    {
        if (r + i >= grid.size() || c + i >= grid[r].size())
            continue;

        if (grid[r][c + i] == '#' && grid[r + i][c] == '#' && grid[r + i][c + i] == '#')
            count++;
    }

    return count;
}

auto count_squares2(std::vector<std::string> &grid, auto r, auto c)
{
    if (grid[r][c] != '#') // top left
        return 0;

    auto count = 0;

    for (int i = 0; i < (int)grid.size(); i++) // row skew
        for (int j = 0; j < (int)grid[r].size(); j++) // col skew
        {
            if (i == 0 && j == 0)
                continue;

            if (r + i < 0 || r + i >= grid.size() || c + j < 0 || c + j >= grid[r + i].size() || grid[r + i][c + j] != '#') // top right
                continue;

            if (r + j < 0 || r + j >= grid.size() || c - i < 0 || c - i >= grid[r + j].size() || grid[r + j][c - i] != '#') // lower left
                continue;

            if (r + i + j < 0 || r + i + j >= grid.size() || c + j - i < 0 || c + j - i >= grid[r + i + j].size() || grid[r + i + j][c + j - i] != '#') // lower right
                continue;

            std::cout << "(r=" << r << ",c=" << c << ") @i=" << i << " j=" << j << std::endl;
            count++;
        }

    return count;
}

auto do_work(std::ifstream &file)
{
    std::vector<std::string> grid;
    std::string s;
    auto count1 = 0, count2 = 0;

    while (file >> s)
        grid.push_back(s);

    for (auto row = 0; row < grid.size() - 1; row++)
        for (auto col = 0; col < grid[row].size() - 1; col++)
        {
            count1 += count_squares1(grid, row, col);
            count2 += count_squares2(grid, row, col);
        }

    return std::make_pair(count1, count2);
}

int main()
{
    std::ifstream file("input.txt");
    auto ans = do_work(file);

    //std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    // assert(part1 == 366);
    // assert(part2 == ); // 1330 wrong, 1043 too low
}
