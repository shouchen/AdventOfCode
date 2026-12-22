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

std::array<Dir, 4> dirs
{
    { up_dir, down_dir, left_dir, right_dir }
};

Pos operator+(const Pos &lhs, const Dir &rhs) { return { lhs.first + rhs.first, lhs.second + rhs.second }; }
Pos operator+=(Pos &lhs, const Dir &rhs) { return lhs = lhs + rhs; }
Dir operator-(const Dir &dir) { return Dir{ -dir.first, -dir.second }; }

using Candidates = uint8_t;

const Candidates all_candidates = 0x3f;

std::map<char, Candidates> symbol_to_candidate
{
    { '|', 1 << 0 },
    { '-', 1 << 1 },
    { 'F', 1 << 2 },
    { '7', 1 << 3 },
    { 'L', 1 << 4 },
    { 'J', 1 << 5 }
};

std::map<char, std::pair<Dir, Dir>> symbol_to_allowed_directions
{
    { '|', { up_dir,   down_dir  } },
    { '-', { left_dir, right_dir } },
    { 'F', { down_dir, right_dir } },
    { '7', { down_dir, left_dir  } },
    { 'L', { up_dir,   right_dir } },
    { 'J', { up_dir,   left_dir  } }
};

std::map<char, int> symbol_to_cost
{
    { '.', 0 },
    { '#', 0 },
    { '|', 2 },
    { '-', 3 },
    { 'F', 5 },
    { '7', 7 },
    { 'L', 11 },
    { 'J', 13 }
};

std::map<Dir, Candidates> connecting_candidates
{
    { { up_dir },    { Candidates(symbol_to_candidate['|'] | symbol_to_candidate['L'] | symbol_to_candidate['J']) } },
    { { down_dir },  { Candidates(symbol_to_candidate['|'] | symbol_to_candidate['F'] | symbol_to_candidate['7']) } },
    { { left_dir },  { Candidates(symbol_to_candidate['-'] | symbol_to_candidate['7'] | symbol_to_candidate['J']) } },
    { { right_dir }, { Candidates(symbol_to_candidate['-'] | symbol_to_candidate['F'] | symbol_to_candidate['L']) } }
};

std::vector<std::string> grid;

auto would_close_loop(Pos pos, char tile)
{
    Dir dir;
    Pos end;
    auto &[dir1, dir2] = symbol_to_allowed_directions[tile];

    // Tiles always double-ended, pick a start dir that begins with '.' and see if it leads backs to other neighbor.
    if (grid[pos.first + dir1.first][pos.second + dir1.second] == '.')
        dir = dir2, end = pos + dir1;
    else
        dir = dir1, end = pos + dir2;

    for (;;)
    {
        pos += dir;

        if (grid[pos.first][pos.second] == '.' || grid[pos.first][pos.second] == '#')
            return pos.first == end.first && pos.second == end.second;

        auto &[dir1, dir2] = symbol_to_allowed_directions[grid[pos.first][pos.second]];
        dir = (dir1 == -dir) ? dir2 : dir1;
    }
}

bool deduce_candidates(const Pos &pos, bool exclude_loops)
{
    Candidates cand = all_candidates;

    for (const auto &i : dirs)
    {
        auto candidates_with_this_direction = connecting_candidates[i];
        auto dir_allowed = false;
        auto dest = pos + i;

        if (dest.first >= 0 && dest.first < grid.size() && dest.second >= 0 && dest.second < grid[0].size())
        {
            auto neighbor = grid[dest.first][dest.second];
            auto neighbor_connects_back = neighbor != '#' && neighbor != '.' && (symbol_to_candidate[neighbor] & connecting_candidates[-i]);

            dir_allowed  = neighbor == '.' || neighbor_connects_back;

            if (neighbor != '.' && neighbor_connects_back)
                cand &= candidates_with_this_direction;  // Eliminate candidates that don't have what a neighbor requires.
        }

        if (!dir_allowed)
            cand &= ~candidates_with_this_direction; // Eliminate candidates where a neighbor doesn't have what is required.
    }

    // (Part Two only) If a candidate would result in a premature loop, also filter it out.
    const std::string symbols = "|-F7LJ";
    if (exclude_loops && !std::has_single_bit(cand))
        for (auto s : symbols)
            if ((symbol_to_candidate[s] & cand) && would_close_loop(pos, s))
                cand &= ~symbol_to_candidate[s];

    if (!std::has_single_bit(cand))
        return false;

    grid[pos.first][pos.second] = symbols[std::countr_zero(cand)];
    return true;
}

auto solve(const std::string &filename, bool exclude_loops)
{
    std::ifstream file(filename);
    std::string line;

    grid.clear();
    while (file >> line)
        grid.push_back(line);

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
            auto symbol_cost = symbol_to_cost[grid[row][col]];
            auto position_factor = 1 + row + 1000 * col;

            cost += symbol_cost * position_factor;
        }

    return cost;
}

int main()
{
    auto part1 = solve("input.txt", false);
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = solve("input.txt", true);
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 7987654246);
    assert(part2 == 8697144750);
    return 0;
}
