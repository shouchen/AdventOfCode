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

auto is_in_bounds(const Pos &pos)
{
    return pos.first >= 0 && pos.first < grid.size() && pos.second >= 0 && pos.second < grid[0].size();
}

auto is_dir_allowed(const Pos &pos, const Dir &dir)
{
    auto dest = pos + dir;
    if (!is_in_bounds(dest))
        return false;

    auto temp = grid[dest.first][dest.second];
    return temp != '#' && (temp == '.' || (symbol_to_candidate[temp] & connecting_candidates[-dir]));
}

auto is_dir_required(const Pos &pos, const Dir &dir)
{
    auto dest = pos + dir;
    if (!is_in_bounds(dest))
        return false;

    auto tile = grid[dest.first][dest.second];
    return tile != '#' && tile != '.' && (symbol_to_candidate[tile] & connecting_candidates[-dir]);
}

auto would_close_loop(Pos pos, char tile)
{
    auto &[dir1, dir2] = symbol_to_allowed_directions[tile];

    Dir dir;
    Pos end;

    // Tiles always double-ended, pick a start dir that starts with a '.' and see if it leads backs to other neighbor.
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
        auto temp = connecting_candidates[i];

        if (is_dir_required(pos, i))
            cand &= temp;  // Eliminate candidates that don't have what a neighbor requires.
        else if (!is_dir_allowed(pos, i))
            cand &= ~temp; // Eliminate candidates where a neighbor doesn't have what is required.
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
