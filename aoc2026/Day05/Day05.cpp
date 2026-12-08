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
std::set<unsigned> seen;

auto read_buttons(std::ifstream &file)
{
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
            buttons.push_back({ Backspace});
    }
}

unsigned press_button(const Button &b, unsigned display)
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
    default:
        assert(false);
    }

    return display;
}

void do_part1(unsigned display, unsigned depth)
{
    if (depth > 3)
        return;

    seen.insert(display);

    for (const auto &b : buttons)
        do_part1(press_button(b, display), depth + 1);
}

void do_part2()
{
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
}

int main()
{
    std::ifstream file("input.txt");
    read_buttons(file);

    do_part1(0, 0);

    auto part1 = 0UL;
    for (auto n : seen)
        part1 += n;

    std::cout << "Part One: " << part1 << std::endl;
    assert(part1 == 21037);
    
    /////// PART 2
    seen.clear();
    do_part2();

    auto part2 = 0UL;
    for (auto i = 0; i < 10000; i++)
        if (seen.find(i) != seen.end())
            part2 += i;

    std::cout << "Part Two: " << part2 << std::endl;

    assert(part2 == 40146633);

    return 0;
}
