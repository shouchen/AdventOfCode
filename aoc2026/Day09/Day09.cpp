#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <array>
#include <bit>
#include <cassert>

using Pos = std::pair<int, int>;
using Dir = std::pair<int, int>;

enum Direction { Up, Down, Left, Right };
std::array<Dir, 4> dir_inc
{
    {{ -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }}
};

using Candidates = uint8_t;
const std::string symbols = "|-F7LJ";
std::map<char, Candidates> symbol_to_candidate
{
    { '|', 1 << 0 },
    { '-', 1 << 1 },
    { 'F', 1 << 2 },
    { '7', 1 << 3 },
    { 'L', 1 << 4 },
    { 'J', 1 << 5 }
};
std::map<char, std::pair<Direction, Direction>> symbol_to_allowed_directions
{
    { '|', { Up,   Down  } },
    { '-', { Left, Right } },
    { 'F', { Down, Right } },
    { '7', { Down, Left  } },
    { 'L', { Up,   Right } },
    { 'J', { Up,   Left  } }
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

Pos operator+(const Pos &lhs, const Dir &rhs) { return { lhs.first + rhs.first, lhs.second + rhs.second }; }
Pos operator+=(Pos &lhs, const Dir &rhs) { return lhs = lhs + rhs; }

const Candidates no_candidates = 0x0, all_candidates = 0x3f;

const Candidates up_connecting    = symbol_to_candidate['|'] | symbol_to_candidate['L'] | symbol_to_candidate['J'];
const Candidates down_connecting  = symbol_to_candidate['|'] | symbol_to_candidate['F'] | symbol_to_candidate['7'];
const Candidates left_connecting  = symbol_to_candidate['-'] | symbol_to_candidate['7'] | symbol_to_candidate['J'];
const Candidates right_connecting = symbol_to_candidate['-'] | symbol_to_candidate['F'] | symbol_to_candidate['L'];

auto get_connecting_candidates(Direction dir)
{
    if (dir == Up)    return up_connecting;
    if (dir == Down)  return down_connecting;
    if (dir == Left)  return left_connecting;
    if (dir == Right) return right_connecting;
    assert(false);
    return Candidates(0);
}

std::vector<std::string> grid;

auto is_dir_allowed(const Pos &pos, const Direction dir)
{
    auto dest = pos + dir_inc[dir];
    if (dest.first < 0 || dest.first >= grid.size() || dest.second < 0 || dest.second >= grid[0].size())
        return false;

    auto temp = grid[dest.first][dest.second];
    auto opp_dir = Direction(dir ^ 1);

    return temp != '#' && (temp == '.' || (symbol_to_candidate[temp] & get_connecting_candidates(opp_dir)));
}

auto is_dir_required(const Pos &pos, const Direction dir)
{
    auto dest = pos + dir_inc[dir];
    if (dest.first < 0 || dest.first >= grid.size() || dest.second < 0 || dest.second >= grid[0].size())
        return false;

    auto tile = grid[dest.first][dest.second];
    auto opp_dir = Direction(dir ^ 1);

    return tile != '.' && tile != '#' && (symbol_to_candidate[tile] & get_connecting_candidates(opp_dir));
}

inline auto turn_right(Dir &dir) { auto temp = dir.first; dir.first = dir.second; dir.second = -temp; }
inline auto turn_left(Dir &dir)  { auto temp = dir.first; dir.first = -dir.second; dir.second= temp; }

////////////////////////////////////////////////////////////////////////////////
// ^^^^^ Above here are mostly all simple utility functions and converters ^^^^^
////////////////////////////////////////////////////////////////////////////////

// TODO: Make business logic clearer in this function
auto would_close_loop(Pos pos, char tile)
{
    // First find the two directions the given tile can connect towards.
    auto &[foo, bar] = symbol_to_allowed_directions[tile];
    Dir dir1 = dir_inc[foo], dir2 = dir_inc[bar];

    // Tiles always double-ended, pick a start dir that starts with a '.' and see if it leads backs to other neighbor.
    Dir dir;
    Pos end;

    if (grid[pos.first + dir1.first][pos.second + dir1.second] == '.')
        dir = dir2, end = pos + dir1;
    else
        dir = dir1, end = pos + dir2;

    for (;;)
    {
        pos += dir;

        switch (grid[pos.first][pos.second])
        {
        case 'F':
        case 'J':
            if (dir.first)
                turn_right(dir);
            else
                turn_left(dir);
            break;
        case '7':
        case 'L':
            if (dir.first)
                turn_left(dir);
            else
                turn_right(dir);
            break;
        case '.':
            return pos.first == end.first && pos.second == end.second;
        }
    }
}

bool deduce_candidates(const Pos &pos, bool exclude_loops)
{
    Candidates cand = all_candidates;

    for (auto i = 0; i < 4; i++)
    {
        auto dir = Direction(i);
        auto temp = get_connecting_candidates(dir);

        if (is_dir_required(pos, dir))
            cand &= temp; // Eliminate candidates that don't have what a neighbor requires.
        else if (!is_dir_allowed(pos, dir))
            cand &= ~temp; // Eliminate candidates where a neighbor doesn't have what is required.
    }

    // (Part Two only) If a candidate would result in a premature loop, also filter it out.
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

    assert(symbol_to_candidate.size() == 6); // make sure nothing accidentally got inserted (while refactoring)
    return 0;
}
