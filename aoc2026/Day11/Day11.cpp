#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <cassert>

auto do_part1(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line, lhs, operand1, operand2, if_, param1, param2;
    char equals = '=', op, conditional_op;

    auto accumulator = 2026LL;

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::cout << line << std::endl;

        iss >> lhs >> equals >> operand1 >> op >> operand2;

        if (iss >> if_ >> param1 >> conditional_op >> param2)
        {
            auto value1 = (param1 == "acc") ? accumulator : stoll(param1);
            auto value2 = (param2 == "acc") ? accumulator : stoll(param2);

            if (conditional_op == '<' && value1 >= value2)
                continue;
            if (conditional_op == '>' && value1 <= value2)
                continue;
        }

        auto value1 = (operand1 == "acc") ? accumulator : stoll(operand1);
        auto value2 = (operand2 == "acc") ? accumulator : stoll(operand2);

        if (op == '+')
            accumulator = value1 + value2;
        else if (op == '-')
            accumulator = value1 - value2;
        else
            assert(false);

        std::cout << "accum=" << accumulator << std::endl << std::endl;
    }

    return accumulator;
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

    assert(part1 == 6410713);
    //assert(part2 == ); // 
    return 0;
}
