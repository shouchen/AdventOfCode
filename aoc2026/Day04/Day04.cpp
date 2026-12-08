#include <iostream>
#include <fstream>
#include <cassert>

auto try_length(const std::string &barcode, int length)
{
    for (auto i = 0; i < length; i++)
    {
        auto c = ' ';

        for (auto j = i; j < barcode.length(); j += length)
        {
            if (barcode[j] == '?')
                continue;

            if (c == ' ')
                c = barcode[j];
            else if (barcode[j] != c)
                return false;
        }
    }

    return true;
}

auto find_min_length(const std::string &barcode)
{
    for (auto length = 1; ; length++)
        if (try_length(barcode, length))
            return length;
}

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::string barcode, big_barcode;
    std::pair<int, int> retval;

    while (file >> barcode)
    {
        big_barcode += barcode;
        retval.first += find_min_length(barcode);
    }

    retval.second = find_min_length(big_barcode);
    return retval;
}

int main()
{
    auto ans = solve("input.txt");
    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    assert(ans.first == 8135);
    assert(ans.second == 1782);
    return 0;
}
