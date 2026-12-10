// Boilerplate code for Advent of Code 2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <cassert>

std::vector<std::string> grid;

auto do_part1(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (file >> line)
        grid.push_back(line);

    return 0;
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

    //assert(part1 == );
    //assert(part2 == );
    return 0;
}
