#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <array>
#include <bit>
#include <cassert>

using Pos = std::pair<int, int>;
using Dir = std::pair<int, int>;

const Dir up_dir{ -1, 0 }, down_dir{ 1, 0 }, left_dir{ 0, -1 }, right_dir{ 0, 1 };

Pos operator+(const Pos &lhs, const Dir &rhs) { return { lhs.first + rhs.first, lhs.second + rhs.second }; }
Pos operator+=(Pos &lhs, const Dir &rhs) { return lhs = lhs + rhs; }
Dir operator-(const Dir &dir) { return Dir{ -dir.first, -dir.second }; }

using Candidates = uint8_t;
const Candidates no_candidates = 0x0, all_candidates = 0x3f;

struct SymbolCharacteristics
{
    Candidates cand = 0;
    std::pair<Dir, Dir> dirs;
    int cost = 0;
};

std::map<char, SymbolCharacteristics> symbols
{
    { '|', { 0x01, { up_dir,   down_dir  },  2 } },
    { '-', { 0x02, { left_dir, right_dir },  3 } },
    { 'F', { 0x04, { down_dir, right_dir },  5 } },
    { '7', { 0x08, { down_dir, left_dir  },  7 } },
    { 'L', { 0x10, { up_dir,   right_dir }, 11 } },
    { 'J', { 0x20, { up_dir,   left_dir  }, 13 } }
};

std::map<Dir, Candidates> dir_to_candidates
{
    { { up_dir },    { Candidates(symbols['|'].cand | symbols['L'].cand | symbols['J'].cand) } },
    { { down_dir },  { Candidates(symbols['|'].cand | symbols['F'].cand | symbols['7'].cand) } },
    { { left_dir },  { Candidates(symbols['-'].cand | symbols['7'].cand | symbols['J'].cand) } },
    { { right_dir }, { Candidates(symbols['-'].cand | symbols['F'].cand | symbols['L'].cand) } }
};

std::vector<std::string> grid;

void read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
        grid.push_back(line);
}
    
auto would_close_loop(Pos pos, char tile)
{
    Dir dir;
    Pos end;
    auto &[dir1, dir2] = symbols[tile].dirs;

    // All tiles double-ended - pick a start dir that begins with '.', see if it leads backs to other neighbor.
    if (grid[pos.first + dir1.first][pos.second + dir1.second] == '.')
        dir = dir2, end = pos + dir1;
    else
        dir = dir1, end = pos + dir2;

    for (;;)
    {
        pos += dir;

        if (grid[pos.first][pos.second] == '.' || grid[pos.first][pos.second] == '#')
            return pos.first == end.first && pos.second == end.second;

        auto &[dir1, dir2] = symbols[grid[pos.first][pos.second]].dirs;
        dir = (dir1 == -dir) ? dir2 : dir1;
    }
}

bool deduce_candidates(const Pos &pos, bool exclude_loops)
{
    Candidates cand = all_candidates;

    for (const auto &[dir, candidates_with_this_direction] : dir_to_candidates)
    {
        auto candidates_to_reject = no_candidates;
        auto dest = pos + dir;

        if (dest.first < 0 || dest.first >= grid.size() || dest.second < 0 || dest.second >= grid[0].size())
        {
            candidates_to_reject = candidates_with_this_direction;
        }
        else
        {
            auto neighbor = grid[dest.first][dest.second];
            if (neighbor == '.')
                continue;

            candidates_to_reject = (neighbor != '#' && symbols[neighbor].cand & dir_to_candidates[-dir])
                ? ~candidates_with_this_direction : candidates_with_this_direction;
        }

        cand &= ~candidates_to_reject;
    }

    if (exclude_loops && !std::has_single_bit(cand))
        for (auto [s, ch] : symbols)
            if ((ch.cand & cand) && would_close_loop(pos, s))
                cand &= ~ch.cand;

    if (!std::has_single_bit(cand))
        return false;

    auto it = std::find_if(symbols.begin(), symbols.end(), [cand](const auto &p) { return p.second.cand == cand; });
    grid[pos.first][pos.second] = it->first;
    return true;
}

auto solve(bool exclude_loops)
{
    for (auto did_something = true; did_something; )
    {
        did_something = false;

        for (auto row = 0; row < grid.size(); row++)
            for (auto col = 0; col < grid[row].size(); col++)
                if (grid[row][col] == '.')
                    if (deduce_candidates({ row, col }, exclude_loops))
                        did_something = true;
    }

    auto cost = 0ULL;

    for (auto row = 0; row < grid.size(); row++)
        for (auto col = 0; col < grid[row].size(); col++)
        {
            auto tile = grid[row][col];
            if (tile != '.' && tile != '#')
                cost += symbols[tile].cost * (1 + row + 1000 * col);
        }

    return cost;
}

int main()
{
    read_data("input.txt");

    auto part1 = solve(false);
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = solve(true);
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 7987654246);
    assert(part2 == 8697144750);
    return 0;
}
