#include <iostream>
#include <fstream>
#include <map>
#include <cassert>

const std::string colors = "roygbv";
const auto num_colors = int(colors.length());

auto place_farthest_color(int &pos, std::map<char, int> &color_count)
{
    for (auto try_next_pos = pos + num_colors; try_next_pos > pos; --try_next_pos)
    {
        auto farthest_color = colors[try_next_pos % num_colors];
        if (color_count[farthest_color])
        {
            pos = try_next_pos;
            --color_count[farthest_color];
            return true;
        }
    }

    return false;
}

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::map<char, int> color_count;
    auto part1 = 0, part2 = 0;

    std::string ins;
    file >> ins;

    for (auto c : ins)
    {
        color_count[c]++;

        while (colors[++part1 % colors.length()] != c);
    }

    while (place_farthest_color(part2, color_count));
    return std::make_pair(part1, part2);
}

int main()
{
    auto ans = solve("input.txt");
    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    assert(ans.first == 3400);
    assert(ans.second == 5599);
    return 0;
}
