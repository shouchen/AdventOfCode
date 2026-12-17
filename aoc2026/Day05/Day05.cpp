#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <queue>
#include <vector>
#include <set>
#include <algorithm>
#include <cassert>

enum Action { Append, Multiply, Divide, Replace, Octal, Backspace };

struct Button
{
    Action action;
    unsigned a, b;
};

std::vector<Button> buttons;

auto read_data(const std::string &filename)
{
    std::ifstream file(filename);
    std::string b;

    while (file >> b)
    {
        if (isdigit(b[1]) && b.length() == 3)
            buttons.push_back({ Append, unsigned(b[1] - '0')});
        else if (b[1] == '*')
            buttons.push_back({ Multiply, unsigned(b[2] - '0') });
        else if (b[1] == '/')
            buttons.push_back({ Divide, unsigned(b[2] - '0') });
        else if (b[2] == '-')
            buttons.push_back({ Replace, unsigned(b[1] - '0'), unsigned(b[4] - '0')});
        else if (b[1] == 'o')
            buttons.push_back({ Octal });
        else if (b[1] == 'b')
            buttons.push_back({ Backspace });
    }
}

auto press_button(const Button &b, unsigned display)
{
    std::ostringstream str;
    std::string s;

    switch (b.action)
    {
    case Append:
        display = 10 * display + b.a;
        break;
    case Multiply:
        display *= b.a;
        break;
    case Divide:
        display /= b.a;
        break;
    case Replace:
        str << display;
        s = str.str();
        std::replace(s.begin(), s.end(), b.a + '0', b.b + '0');
        display = std::strtoul(s.c_str(), NULL, 10);
        break;
    case Octal:
        str << std::oct << display;
        display = std::strtoul(str.str().c_str(), NULL, 10);
        break;
    case Backspace:
        display /= 10;
        break;
    }

    return display;
}

auto recur(unsigned display, unsigned depth, std::set<unsigned> &seen)
{
    if (depth > 3)
        return;

    seen.insert(display);

    for (const auto &b : buttons)
        recur(press_button(b, display), depth + 1, seen);
}

auto do_part1()
{
    std::set<unsigned> seen;
    auto retval = 0UL;

    recur(0, 0, seen);

    for (auto n : seen)
        retval += n;

    return retval;
}

auto do_part2()
{
    std::set<unsigned> seen;
    std::queue<int> q;

    q.push(0);

    while (!q.empty())
    {
        auto display = q.front();
        q.pop();

        if (seen.find(display) != seen.end())
            continue;

        seen.insert(display);

        for (const auto &b : buttons)
        {
            auto next_val = press_button(b, display);
            if (next_val <= 9999)
                q.push(next_val);
        }
    }

    auto retval = 0UL;
    for (auto i = 0; i < 10000; i++)
        if (seen.find(i) != seen.end())
            retval += i;

    return retval;
}

int main()
{
    read_data("input.txt");

    auto part1 = do_part1();
    auto part2 = do_part2();

    std::cout << "Part One: " << part1 << std::endl;
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 21037);
    assert(part2 == 40146633);
    return 0;
}
