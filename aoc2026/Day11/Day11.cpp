#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <cassert>

std::vector<std::string> instructions;

inline auto test_inequality(long long lhs, char op, long long rhs)
{
    return (op == '<') && lhs < rhs || (op == '>') && lhs > rhs;
}

auto read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line))
        instructions.push_back(line);
}

auto do_part1()
{
    std::string acc_, operand1, operand2, if_, param1, param2;
    auto equals = '=', op = ' ', conditional_op = ' ';
    auto acc = 2026LL;

    for (const auto &line : instructions)
    {
        std::istringstream iss(line);
        iss >> acc_ >> equals >> operand1 >> op >> operand2;

        if (!(iss >> if_ >> acc_ >> conditional_op >> param2) || test_inequality(acc, conditional_op, stoll(param2)))
            acc = (op == '+') ? (acc + stoll(operand2)) : (stoll(operand1) - acc);
    }

    return acc;
}

auto do_part2()
{
    std::vector<long long> ans{ 2026LL };

    for (auto i = (long long)instructions.size() - 1; i >= 0LL; --i)
    {
        std::string lhs, operand1, operand2, if_, param1, param2;
        char equals = '=', op, conditional_op;
        std::set<long long> next;

        std::istringstream iss(instructions[i]);
        iss >> lhs >> equals >> operand1 >> op >> operand2;

        auto is_conditional = false;
        if (iss >> if_ >> param1 >> conditional_op >> param2)
            is_conditional = true;

        for (auto j : ans)
        {
            auto temp = (op == '+') ? j - stoll(operand2) : stoll(operand1) - j;

            if (is_conditional)
            {
                auto val = stoll(param2);

                if (test_inequality(temp, conditional_op, val))
                    next.insert(temp);

                if (!test_inequality(j, conditional_op, val))
                    next.insert(j);
            }
            else
            {
                next.insert(temp);
            }
        }

        // ans will be automatically sorted and de-duped with this
        ans.clear();
        for (auto j : next)
            ans.push_back(j);
    }

    return ans.size();
}

int main()
{
    read_data("input.txt");

    auto part1 = do_part1();
    std::cout << "Part One: " << part1 << std::endl;
    
    auto part2 = do_part2();
    std::cout << "Part Two: " << part2 << std::endl;

    //assert(part1 == 6410713);
    //assert(part2 == );
    return 0;
}
