#include <iostream>
#include <fstream>
#include <map>
#include <cassert>

auto do_work(const std::string &ins)
{
    auto pos = 0;

    for (auto c : ins)
    {
        auto tmp = pos % 6;
        switch (c)
        {
        case 'r':
            while (++pos % 6 != 0);
            break;
        case 'o':
            while (++pos % 6 != 1);
            break;
        case 'y':
            while (++pos % 6 != 2);
            break;
        case 'g':
            while (++pos % 6 != 3);
            break;
        case 'b':
            while (++pos % 6 != 4);
            break;
        case 'v':
            while (++pos % 6 != 5);
            break;
        default:
            assert(false);
        }
    }

    return pos;
}

auto do_work2(const std::string &ins)
{
    std::map<char, int> d;

    auto pos = 0;

    for (auto c : ins)
        d[c]++;

    for (;;)
    {
        switch (pos % 6)
        {
        case 0: // if pos % 6 == 0, then r, v, b, g, y, o
            if (d['r'] > 0)
                pos += 6, d['r']--;
            else if (d['v'] > 0)
                pos += 5, d['v']--;
            else if (d['b'] > 0)
                pos += 4, d['b']--;
            else if (d['g'] > 0)
                pos += 3, d['g']--;
            else if (d['y'] > 0)
                pos += 2, d['y']--;
            else if (d['o'] > 0)
                pos += 1, d['o']--;
            else
                return pos;
            break;
        case 1: // if pos % 6 == 1, then o, r, v, b, g, y
            if (d['o'] > 0)
                pos += 6, d['o']--;
            else if (d['r'] > 0)
                pos += 5, d['r']--;
            else if (d['v'] > 0)
                pos += 4, d['v']--;
            else if (d['b'] > 0)
                pos += 3, d['b']--;
            else if (d['g'] > 0)
                pos += 2, d['g']--;
            else if (d['y'] > 0)
                pos += 1, d['y']--;
            else
                return pos;
            break;
        case 2: // if pos % 6 == 2, then y, o, r, v, b, g
            if (d['y'] > 0)
                pos += 6, d['y']--;
            else if (d['o'] > 0)
                pos += 5, d['o']--;
            else if (d['r'] > 0)
                pos += 4, d['r']--;
            else if (d['v'] > 0)
                pos += 3, d['v']--;
            else if (d['b'] > 0)
                pos += 2, d['b']--;
            else if (d['g'] > 0)
                pos += 1, d['g']--;
            else
                return pos;
            break;
        case 3: // if pos % 6 == 3, then g, y, o, r, v, b
            if (d['g'] > 0)
                pos += 6, d['g']--;
            else if (d['y'] > 0)
                pos += 5, d['y']--;
            else if (d['o'] > 0)
                pos += 4, d['o']--;
            else if (d['r'] > 0)
                pos += 3, d['r']--;
            else if (d['v'] > 0)
                pos += 2, d['v']--;
            else if (d['b'] > 0)
                pos += 1, d['b']--;
            else
                return pos;
            break;
        case 4: // if pos % 6 == 4, then b, g, y, o, r, v
            if (d['b'] > 0)
                pos += 6, d['b']--;
            else if (d['g'] > 0)
                pos += 5, d['g']--;
            else if (d['y'] > 0)
                pos += 4, d['y']--;
            else if (d['o'] > 0)
                pos += 3, d['o']--;
            else if (d['r'] > 0)
                pos += 2, d['r']--;
            else if (d['v'] > 0)
                pos += 1, d['v']--;
            else
                return pos;
            break;
        case 5: // if pos % 6 == 5, then v, b, g, y, o, r
            if (d['v'] > 0)
                pos += 6, d['v']--;
            else if (d['b'] > 0)
                pos += 5, d['b']--;
            else if (d['g'] > 0)
                pos += 4, d['g']--;
            else if (d['y'] > 0)
                pos += 3, d['y']--;
            else if (d['o'] > 0)
                pos += 2, d['o']--;
            else if (d['r'] > 0)
                pos += 1, d['r']--;
            else
                return pos;
            break;
        }
    }
}

int main()
{
    std::ifstream file("input.txt");
    auto ins = std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    auto part1 = do_work(ins);
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = do_work2(ins);
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 3400);
    assert(part2 == 5599);
    return 0;
}
