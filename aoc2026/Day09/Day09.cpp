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
std::vector<std::vector<Candidates>> candidate_grid;
const std::string symbols = "|-F7LJ";
std::map<char, Candidates> symbol_to_candidate = {
    {'|', 1 << 0},
    {'-', 1 << 1},
    {'F', 1 << 2},
    {'7', 1 << 3},
    {'L', 1 << 4},
    {'J', 1 << 5},
    {'#', 1 << 6}
};
bool solved(int row, int col)
{
    return std::has_single_bit(candidate_grid[row][col]);
}
void eliminate(int row, int col, char c)
{
    auto cand = symbol_to_candidate[c];
    candidate_grid[row][col] &= ~cand;
}
char value(int row, int col) // assumes we already know that c has a single bit set
{
    auto val = std::countr_zero(candidate_grid[row][col]);
    return symbols[val];
}


auto deduce_traces()
{
    auto did_something = false;

    for (auto row = 0; row < grid.size(); row++)
    {
        for (auto col = 0; col < grid[row].size(); col++)
        {
            if (grid[row][col] != '.')
                continue;

            // If "above" neighbor doesn't connect downward, eliminate current candidates that must connect upward.
            if (row == 0 || grid[row - 1][col] == '#' || grid[row - 1][col] == '-' || grid[row - 1][col] == 'L' || grid[row - 1][col] == 'J')
            {
                eliminate(row, col, '|'); eliminate(row, col, 'L'); eliminate(row, col, 'J');
            }

            // If "below" neighbor doesn't connect upward, eliminate current candidates that must connect downward.
            if (row == grid.size() - 1 || grid[row + 1][col] == '#' || grid[row + 1][col] == '-' || grid[row + 1][col] == 'F' || grid[row + 1][col] == '7')
            {
                eliminate(row, col, '|'); eliminate(row, col, 'F'); eliminate(row, col, '7');
            }

            // If "left" neighbor doesn't connect rightward, eliminate current candidates that must connect leftward.
            if (col == 0 || grid[row][col - 1] == '#' || grid[row][col - 1] == '|' || grid[row][col - 1] == '7' || grid[row][col - 1] == 'J')
            {
                eliminate(row, col, '-'); eliminate(row, col, '7'); eliminate(row, col, 'J');
            }

            // If "right" neighbor doesn't connect leftward, eliminate current candidates that must connect rightward.
            if (col == grid[row].size() - 1 || grid[row][col + 1] == '#' || grid[row][col + 1] == '|' || grid[row][col + 1] == 'F' || grid[row][col + 1] == 'L')
            {
                eliminate(row, col, '-'); eliminate(row, col, 'F'); eliminate(row, col, 'L');
            }

            // Next: Look at all pairs of directions. If any two are required, eliminate the third (no "T" situation).
            auto cand = candidate_grid[row][col];

            // up and down required - must be |
            if (row > 0 && row < grid.size() - 1 && 
                (grid[row - 1][col] == '|' || grid[row - 1][col] == 'F' || grid[row - 1][col] == '7') &&
                (grid[row + 1][col] == '|' || grid[row + 1][col] == 'L' || grid[row + 1][col] == 'J'))
            {
                candidate_grid[row][col] = symbol_to_candidate['|'];
            }

            // left and right required - must be -
            if (col > 0 && col < grid[row].size() - 1 &&
                (grid[row][col - 1] == '-' || grid[row][col - 1] == 'F' || grid[row][col - 1] == 'L') &&
                (grid[row][col + 1] == '-' || grid[row][col + 1] == '7' || grid[row][col + 1] == 'J'))
            {
                candidate_grid[row][col] = symbol_to_candidate['-'];
            }

            // right and down required - must be F
            if (row < grid.size() - 1 && col < grid[row].size() - 1 &&
                (grid[row][col + 1] == '-' || grid[row][col + 1] == '7' || grid[row][col + 1] == 'J') &&
                (grid[row + 1][col] == '|' || grid[row + 1][col] == 'L' || grid[row + 1][col] == 'J'))
            {
                candidate_grid[row][col] = symbol_to_candidate['F'];
            }

            // left and down required - must be 7
            if (row < grid.size() - 1 && col > 0 &&
                (grid[row][col - 1] == '-' || grid[row][col - 1] == 'F' || grid[row][col - 1] == 'L') &&
                (grid[row + 1][col] == '|' || grid[row + 1][col] == 'L' || grid[row + 1][col] == 'J'))
            {
                candidate_grid[row][col] = symbol_to_candidate['7'];
            }

            // up and right required - must be L
            if (row > 0 && col > 0 &&
                (grid[row - 1][col] == '|' || grid[row - 1][col] == 'F' || grid[row - 1][col] == '7') &&
                (grid[row][col + 1] == '-' || grid[row][col + 1] == '7' || grid[row][col + 1] == 'J'))
            {
                candidate_grid[row][col] = symbol_to_candidate['L'];
            }

            // up and left required - must be J
            if (row > 0 && col > 0 &&
                (grid[row - 1][col] == '|' || grid[row - 1][col] == 'F' || grid[row - 1][col] == '7') &&
                (grid[row][col - 1] == '-' || grid[row][col - 1] == 'F' || grid[row][col - 1] == 'L'))
            {
                candidate_grid[row][col] = symbol_to_candidate['J'];
            }

            if (solved(row, col))
            {
                grid[row][col] = value(row, col);
                //dump_grid();
                did_something = true;
            }
        }
    }

    return did_something;
}

auto do_part1(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
    {
        grid.push_back(line);

        candidate_grid.push_back(std::vector<Candidates>());
        for (auto c : line)
            if (c == '.')
                candidate_grid.back().push_back(0x3f); // start with all candidates except '#'
            else
                candidate_grid.back().push_back(0); // who cares for now
    }

    while (deduce_traces())
        ;

    return compute_cost();
}

auto do_part2(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
        ;

    return 0;
}

int main()
{
    auto part1 = do_part1("input.txt");
    std::cout << "Part One: " << part1 << std::endl; // 

    auto part2 = do_part2("input.txt");
    std::cout << "Part Two: " << part2 << std::endl; // 

    assert(part1 == 7987654246);
    //assert(part2 == );
    return 0;
}
