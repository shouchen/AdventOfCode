#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <bit>
#include <cassert>

using Candidates = uint8_t;
const std::string symbols = "|-F7LJ";
std::map<char, Candidates> symbol_to_candidate = {
    { '|', 1 << 0 },
    { '-', 1 << 1 },
    { 'F', 1 << 2 },
    { '7', 1 << 3 },
    { 'L', 1 << 4 },
    { 'J', 1 << 5 }
};
std::map<char, Candidates> symbol_to_cost = {
    { '|', 2 },
    { '-', 3 },
    { 'F', 5 },
    { '7', 7 },
    { 'L', 11 },
    { 'J', 13 },
    { '.', 0 },
    { '#', 0 },
};
const Candidates all_candidates = 0x3f;

std::vector<std::string> grid;

auto would_close_loop(int row, int col, char tile)
{
    // tile always double-ended, pick dirn that doesn't start with a '.' and see if it leads backs to same place
    auto start_row = row, start_col = col;
    auto row_dir = 0, col_dir = 0, end_row = 0, end_col = 0;

    switch (tile)
    {
    case '|':
        if (grid[row - 1][col] == '.')
            row_dir = 1, col_dir = 0, end_row = row - 1, end_col = col;
        else
            row_dir = -1, col_dir = 0, end_row = row + 1, end_col = col;
        break;
    case '-':
        if (grid[row][col - 1] == '.')
            row_dir = 0, col_dir = 1, end_row = 0, end_col = col - 1;
        else
            row_dir = 0, col_dir = -1, end_row = row, end_col = col + 1;
        break;
    case 'F':
        if (grid[row + 1][col] == '.')
            row_dir = 0, col_dir = 1, end_row = row + 1, end_col = col;
        else
            row_dir = 1; col_dir = 0, end_row = row, end_col = col + 1;
        break;
    case '7':
        if (grid[row + 1][col] == '.')
            row_dir = 0, col_dir = -1, end_row = row + 1, end_col = col;
        else
            row_dir = 1, col_dir = 0, end_row = row, end_col = col - 1;
        break;
    case 'L':
        if (grid[row - 1][col] == '.')
            row_dir = 0, col_dir = 1, end_row = row - 1, end_col = col;
        else
            row_dir = -1, col_dir = 0, end_row = row, end_col = col + 1;
        break;
    case 'J':
        if (grid[row - 1][col] == '.')
            row_dir = 0, col_dir = -1, end_row = row - 1, end_col = col;
        else
            row_dir = -1, col_dir = 0, end_row = row, end_col = col - 1;
        break;
    }

    for (;;)
    {
        row += row_dir, col += col_dir;

        switch (grid[row][col])
        {
        case 'F':
            if (row_dir == -1)
                row_dir = 0, col_dir = 1;
            else if (col_dir == -1)
                row_dir = 1, col_dir = 0;
            break;
        case '7':
            if (col_dir == 1)
                row_dir = 1, col_dir = 0;
            else if (row_dir == -1)
                row_dir = 0, col_dir = -1;
            break;
        case 'L':
            if (col_dir == -1)
                row_dir = -1, col_dir = 0;
            else if (row_dir == 1)
                row_dir = 0, col_dir = 1;
            break;
        case 'J':
            if (col_dir == 1)
                row_dir = -1, col_dir = 0;
            else if (row_dir == 1)
                row_dir = 0, col_dir = -1;
            break;
        case '.':
            return row == end_row && col == end_col;
            break;
        }
    }
}

auto get_candidates(int row, int col, bool exclude_loops)
{
    Candidates cand = all_candidates;

    // First: Eliminate connectors that definitely won't work.
    bool up_allowed = row > 0 && grid[row - 1][col] != '#' && grid[row - 1][col] != '-' && grid[row - 1][col] != 'L' && grid[row - 1][col] != 'J';
    bool down_allowed = row < grid.size() - 1 && grid[row + 1][col] != '#' && grid[row + 1][col] != '-' && grid[row + 1][col] != 'F' && grid[row + 1][col] != '7';
    bool left_allowed = col > 0 && grid[row][col - 1] != '#' && grid[row][col - 1] != '|' && grid[row][col - 1] != '7' && grid[row][col - 1] != 'J';
    bool right_allowed = col < grid[row].size() - 1 && grid[row][col + 1] != '#' && grid[row][col + 1] != '|' && grid[row][col + 1] != 'F' && grid[row][col + 1] != 'L';

    if (!up_allowed || !down_allowed)
        cand &= ~symbol_to_candidate['|'];
    if (!left_allowed || !right_allowed)
        cand &= ~symbol_to_candidate['-'];
    if (!down_allowed || !right_allowed)
        cand &= ~symbol_to_candidate['F'];
    if (!down_allowed || !left_allowed)
        cand &= ~symbol_to_candidate['7'];
    if (!up_allowed || !right_allowed)
        cand &= ~symbol_to_candidate['L'];
    if (!up_allowed || !left_allowed)
        cand &= ~symbol_to_candidate['J'];

    // Eliminate candidates that don't contain the required directions.
    bool up_required = row > 0 && (grid[row - 1][col] == '|' || grid[row - 1][col] == 'F' || grid[row - 1][col] == '7');
    bool down_required = row < grid[row].size() - 1 && (grid[row + 1][col] == '|' || grid[row + 1][col] == 'L' || grid[row + 1][col] == 'J');
    bool left_required = col > 0 && (grid[row][col - 1] == '-' || grid[row][col - 1] == 'F' || grid[row][col - 1] == 'L');
    bool right_required = col < grid[row].size() - 1 && (grid[row][col + 1] == '-' || grid[row][col + 1] == '7' || grid[row][col + 1] == 'J');

    if (up_required)
        cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['F'] | symbol_to_candidate['7']);
    if (down_required)
        cand &= ~(symbol_to_candidate['-'] | symbol_to_candidate['L'] | symbol_to_candidate['J']);
    if (left_required)
        cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['F'] | symbol_to_candidate['L']);
    if (right_required)
        cand &= ~(symbol_to_candidate['|'] | symbol_to_candidate['7'] | symbol_to_candidate['J']);

    // If any two directions are required, there is only one possibility (no "T" situations).
    if (up_required && down_required)
        cand = symbol_to_candidate['|'];
    if (left_required && right_required)
        cand = symbol_to_candidate['-'];
    if (right_required && down_required)
        cand = symbol_to_candidate['F'];
    if (left_required && down_required)
        cand = symbol_to_candidate['7'];
    if (up_required && right_required)
        cand = symbol_to_candidate['L'];
    if (up_required && left_required)
        cand = symbol_to_candidate['J'];

    // (Part Two only) If a candidate would result in a premature loop, also filter it out
    if (exclude_loops && !std::has_single_bit(cand))
    {
         if ((symbol_to_candidate['|'] & cand) && would_close_loop(row, col, '|'))
             cand &= ~symbol_to_candidate['|'];
         if ((symbol_to_candidate['-'] & cand) && would_close_loop(row, col, '-'))
             cand &= ~symbol_to_candidate['-'];
         if ((symbol_to_candidate['F'] & cand) && would_close_loop(row, col, 'F'))
             cand &= ~symbol_to_candidate['F'];
         if ((symbol_to_candidate['7'] & cand) && would_close_loop(row, col, '7'))
             cand &= ~symbol_to_candidate['7'];
         if ((symbol_to_candidate['L'] & cand) && would_close_loop(row, col, 'L'))
             cand &= ~symbol_to_candidate['L'];
         if ((symbol_to_candidate['J'] & cand) && would_close_loop(row, col, 'J'))
             cand &= ~symbol_to_candidate['J'];
    }

    return cand;
}

auto deduce_traces(bool exclude_loops)
{
    auto did_something = false;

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
 
    return did_something;
}

auto solve(bool exclude_loops)
{
    while (deduce_traces(exclude_loops)) 
        ; // requires multiple passes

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

void read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
        grid.push_back(line);
}

int main()
{
    read_data("input.txt");

    auto part1 = solve(false);
    std::cout << "Part One: " << part1 << std::endl; // 

    auto part2 = solve(true);
    std::cout << "Part Two: " << part2 << std::endl; // 

    assert(part1 == 7987654246);
    assert(part2 == 8697144750);
    return 0;
}
