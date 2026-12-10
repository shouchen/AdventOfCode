#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <bit>
#include <cassert>

std::vector<std::string> grid;

auto compute_cost()
{
    auto cost = 0ULL;

    for (auto row = 0; row < grid.size(); row++)
    {
        for (auto col = 0; col < grid[row].size(); col++)
        {
            auto this_cost = 0;
            switch (grid[row][col])
            {
            case '|': this_cost =  2; break;
            case '-': this_cost =  3; break;
            case 'F': this_cost =  5; break;
            case '7': this_cost =  7; break;
            case 'L': this_cost = 11; break;
            case 'J': this_cost = 13; break;
            case '.': this_cost =  0; break;
            case '#': this_cost =  0; break;
            default:
                assert(false);
            }

            auto position_factor = 1 + row + 1000 * col;

            cost += this_cost * position_factor;
        }
    }
    return cost;
}

void dump_grid()
{
    for (auto row = 0; row < grid.size(); row++)
    {
        for (auto col = 0; col < grid[row].size(); col++)
            std::cout << grid[row][col];

        std::cout << std::endl;
    }
    std::cout << std::endl;
}

using Candidates = uint8_t;
const std::string symbols = "|-F7LJ";
std::map<char, Candidates> symbol_to_candidate = {
    {'|', 1 << 0},
    {'-', 1 << 1},
    {'F', 1 << 2},
    {'7', 1 << 3},
    {'L', 1 << 4},
    {'J', 1 << 5}
};

auto would_close_loop(int row, int col, char tile)
{
    // tile will be a double-ended one, pick dirn (of the two) that doesn't start with a '.' and see if it comes backs to same place
    auto start_row = row, start_col = col;
    auto end_row = 0, end_col = 0;
    auto row_dir = 0, col_dir = 0;

    switch (tile)
    {
    case '|':
        row_dir = -1; col_dir = 0;
        end_row = row + 1, end_col = col;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 1; col_dir = 0;
            end_row = row - 1, end_col = col;
        }
        break;
    case '-':
        row_dir = 0, col_dir = -1;
        end_row = row, end_col = col + 1;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 0; col_dir = 1;
            end_row = 0, end_col = col - 1;
        }
        break;
    case 'F':
        row_dir = 1; col_dir = 0;
        end_row = row, end_col = col + 1;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 0; col_dir = 1;
            end_row = row + 1, end_col = col;
        }
        break;
    case '7':
        row_dir = 1; col_dir = 0;
        end_row = row, end_col = col - 1;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 0; col_dir = -1;
            end_row = row + 1, end_col = col;
        }
        break;
    case 'L':
        row_dir = -1; col_dir = 0;
        end_row = row, end_col = col + 1;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 0; col_dir = 1;
            end_row = row - 1, end_col = col;
        }
        break;
    case 'J':
        row_dir = -1; col_dir = 0;
        end_row = row, end_col = col - 1;
        if (grid[row + row_dir][col + col_dir] == '.')
        {
            row_dir = 0; col_dir = -1;
            end_row = row - 1, end_col = col;
        }
        break;
    default:
        assert(false);
    }

    //if (tile == '|' || tile == 'L' || tile == 'J')
    //    row_dir = -1, col_dir = 0;
    //else if (tile == 'F' || tile == '7')
    //    row_dir = 1, col_dir = 0;
    //else if (tile == '-')
    //    row_dir = 0, col_dir = -1;

    //end_row = row - row_dir, end_col = col - col_dir;

    for (;;)
    {
        row += row_dir, col += col_dir;
        tile = grid[row][col];

        if (tile == 'F')
        {
            if (row_dir == -1)
                row_dir = 0, col_dir = 1;
            else if (col_dir == -1)
                row_dir = 1, col_dir = 0;
            else
                assert(false);
        }
        else if (tile == '7')
        {
            if (col_dir == 1)
                row_dir = 1, col_dir = 0;
            else if (row_dir == -1)
                row_dir = 0, col_dir = -1;
            else
                assert(false);
        }
        else if (tile == 'L')
        {
            if (col_dir == -1)
                row_dir = -1, col_dir = 0;
            else if (row_dir == 1)
                row_dir = 0, col_dir = 1;
            else
                assert(false);
        }
        else if (tile == 'J')
        {
            if (col_dir == 1)
                row_dir = -1, col_dir = 0;
            else if (row_dir == 1)
                row_dir = 0, col_dir = - 1;
            else
                assert(false);
        }
        else if (tile == '.')
        {
            return row == end_row && col == end_col;
        }
    }
    return false;
}

auto get_candidates(int row, int col, bool exclude_loops)
{
    Candidates cand = 0x3f;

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
    {
        for (auto col = 0; col < grid[row].size(); col++)
        {
            if (grid[row][col] != '.')
                continue;

            auto cand = get_candidates(row, col, exclude_loops);
            if (std::has_single_bit(cand))
            {
                grid[row][col] = symbols[std::countr_zero(cand)];
                //dump_grid();
                did_something = true;
            }
        }
    }

    return did_something;
}

auto solve(bool exclude_loops)
{
    while (deduce_traces(exclude_loops)) // may require multiple passes
        ;

    //if (exclude_loops) // try last one again that didn't work (easier debugging)
    //    auto debug = deduce_traces(exclude_loops);

    return compute_cost();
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

    // OK leave partial grid from part1 intact and continue, or just run this alone
    auto part2 = solve(true);
    std::cout << "Part Two: " << part2 << std::endl; // 

    assert(part1 == 7987654246);
    assert(part2 == 8697144750);
    return 0;
}
