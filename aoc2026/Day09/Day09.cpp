#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <bit>
#include <cassert>

using Candidates = uint8_t;
const std::string symbols = "|-F7LJ";
std::map<char, Candidates> symbol_to_candidate =
{
    { '|', 1 << 0 },
    { '-', 1 << 1 },
    { 'F', 1 << 2 },
    { '7', 1 << 3 },
    { 'L', 1 << 4 },
    { 'J', 1 << 5 }
};
std::map<char, int> symbol_to_cost =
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

//enum Direction { Up = 0x1, Down = 0x2, Left = 0x4, Right = 0x8 };
//std::map<char, uint8_t> symbol_to_dirs =
//{
//    { '|', Up   | Down },
//    { '-', Left | Right },
//    { 'F', Up   | Right },
//    { '7', Up   | Left },
//    { 'L', Down | Right },
//    { 'J', Down | Left },
//    { '#', 0 },
//};

const Candidates all_candidates = 0x3f;
std::vector<std::string> grid;

inline auto turn_right(int &row_dir, int &col_dir)
{
    auto temp = row_dir; row_dir = col_dir; col_dir = -temp;
}

inline auto turn_left(int &row_dir, int &col_dir)
{
    auto temp = row_dir; row_dir = -col_dir; col_dir = temp;
}

void read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
        grid.push_back(line);
}

auto would_close_loop(int row, int col, char tile)
{
    // First find the two directions the given tile can connect in.
    auto row_dir1 = 0, col_dir1 = 0, row_dir2 = 0, col_dir2 = 0;
    switch (tile)
    {
    case '|': row_dir1 = -1, col_dir1 =  0, row_dir2 = 1, col_dir2 =  0; break;
    case '-': row_dir1 =  0, col_dir1 = -1, row_dir2 = 0, col_dir2 =  1; break;
    case 'F': row_dir1 =  1, col_dir1 =  0, row_dir2 = 0, col_dir2 =  1; break;
    case '7': row_dir1 =  1, col_dir1 =  0, row_dir2 = 0, col_dir2 = -1; break;
    case 'L': row_dir1 = -1, col_dir1 =  0, row_dir2 = 0, col_dir2 =  1; break;
    case 'J': row_dir1 = -1, col_dir1 =  0, row_dir2 = 0, col_dir2 = -1; break;
    }

    // Tiles always double-ended, pick a start dir that starts with a '.' and see if it leads backs to other neighbor.
    auto row_dir = 0, col_dir = 0, end_row = 0, end_col = 0;
    if (grid[row + row_dir1][col + col_dir1] == '.')
        row_dir = row_dir2, col_dir = col_dir2, end_row = row + row_dir1, end_col = col + col_dir1;
    else
        row_dir = row_dir1, col_dir = col_dir1, end_row = row + row_dir2, end_col = col + col_dir2;

    for (;;)
    {
        row += row_dir, col += col_dir;

        switch (grid[row][col])
        {
        case 'F':
        case 'J':
            if (row_dir)
                turn_right(row_dir, col_dir);
            else
                turn_left(row_dir, col_dir);
            break;
        case '7':
        case 'L':
            if (row_dir)
                turn_left(row_dir, col_dir);
            else
                turn_right(row_dir, col_dir);
            break;
        case '.':
            return row == end_row && col == end_col;
        }
    }
}

auto get_candidates(int row, int col, bool exclude_loops)
{
    Candidates cand = all_candidates;

    // Eliminate connectors that definitely don't work.
    auto up_disallowed =    row == 0                    || grid[row - 1][col] == '#' || grid[row - 1][col] == '-' || grid[row - 1][col] == 'L' || grid[row - 1][col] == 'J';
    auto down_disallowed =  row == grid.size() - 1      || grid[row + 1][col] == '#' || grid[row + 1][col] == '-' || grid[row + 1][col] == 'F' || grid[row + 1][col] == '7';
    auto left_disallowed =  col == 0                    || grid[row][col - 1] == '#' || grid[row][col - 1] == '|' || grid[row][col - 1] == '7' || grid[row][col - 1] == 'J';
    auto right_disallowed = col == grid[row].size() - 1 || grid[row][col + 1] == '#' || grid[row][col + 1] == '|' || grid[row][col + 1] == 'F' || grid[row][col + 1] == 'L';

    if (up_disallowed)    cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['L'] | symbol_to_candidate['J']);
    if (down_disallowed)  cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['F'] | symbol_to_candidate['7']);
    if (left_disallowed)  cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['7'] | symbol_to_candidate['J']);
    if (right_disallowed) cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['F'] | symbol_to_candidate['L']);

    // Eliminate candidates that don't contain the required directions.
    auto up_required =    row > 0                    && (grid[row - 1][col] == '|' || grid[row - 1][col] == 'F' || grid[row - 1][col] == '7');
    auto down_required =  row < grid[row].size() - 1 && (grid[row + 1][col] == '|' || grid[row + 1][col] == 'L' || grid[row + 1][col] == 'J');
    auto left_required =  col > 0                    && (grid[row][col - 1] == '-' || grid[row][col - 1] == 'F' || grid[row][col - 1] == 'L');
    auto right_required = col < grid[row].size() - 1 && (grid[row][col + 1] == '-' || grid[row][col + 1] == '7' || grid[row][col + 1] == 'J');

    if (up_required)    cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['F'] | symbol_to_candidate['7']);
    if (down_required)  cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['L'] | symbol_to_candidate['J']);
    if (left_required)  cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['F'] | symbol_to_candidate['L']);
    if (right_required) cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['7'] | symbol_to_candidate['J']);

    // If any two directions are required, there is only one possibility (no "T" situations).
    if (up_required    && down_required)  cand = symbol_to_candidate['|'];
    if (left_required  && right_required) cand = symbol_to_candidate['-'];
    if (right_required && down_required)  cand = symbol_to_candidate['F'];
    if (left_required  && down_required)  cand = symbol_to_candidate['7'];
    if (up_required    && right_required) cand = symbol_to_candidate['L'];
    if (up_required    && left_required)  cand = symbol_to_candidate['J'];

    // (Part Two only) If a candidate would result in a premature loop, also filter it out.
    if (exclude_loops && !std::has_single_bit(cand))
        for (auto s : symbols)
            if ((symbol_to_candidate[s] & cand) && would_close_loop(row, col, s))
                cand &= ~symbol_to_candidate[s];

    return cand;
}

auto solve(bool exclude_loops)
{
    // Repeatedly try to deduce unknown tiles
    for (auto did_something = true; did_something; )
    {
        did_something = false;

        for (auto row = 0; row < grid.size(); row++)
            for (auto col = 0; col < grid[row].size(); col++)
                if (grid[row][col] == '.')
                {
                    auto cand = get_candidates(row, col, exclude_loops);
                    if (std::has_single_bit(cand))
                    {
                        grid[row][col] = symbols[std::countr_zero(cand)];
                        did_something = true;

                    }
                }
    }

    // Calculate cost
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
    read_data("input.txt");

    auto part1 = solve(false);
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = solve(true);
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 7987654246);
    assert(part2 == 8697144750);
    return 0;
}
