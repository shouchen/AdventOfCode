#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>
#include <cassert>

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::map<int, int> freq;
    auto n = 0;

    while (file >> n)
        freq[n]++;

    std::vector<std::pair<int, int>> d;
    for (const auto &[key, value] : freq)
        d.push_back({ key, value });

    std::sort(d.begin(), d.end(), [](const auto &a, const auto &b) { return a.second > b.second; });

    auto first = d[0].first * d[1].first * d[2].first;
    auto second = d[d.size() - 1].first * d[d.size() - 2].first * d[d.size() - 3].first;
    return std::make_pair(first, second);
}

int main()
{
    auto ans = solve("input.txt");
    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second<< std::endl;

    assert(ans.first == 147517440);
    assert(ans.second == 333520242);
    return 0;
}
