#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>

auto solve(const std::string &seed, unsigned long long start, int length)
{
    // work backwards from the final indices
    auto len = start + length, step_start = 0ULL, step_count = 0ULL;

    for (unsigned long long cur_len = seed.size(); cur_len < len; cur_len += ++step_count)
        step_start = cur_len;

    // make list of indices we care about
    std::vector<unsigned long long> indices;
    for (auto i = 0; i < length; i++)
        indices.push_back(start + i - 1);

    // work back down our steps, adjusting the indices within the step down
    while (step_count--)
    {
        for (auto &i : indices)
            if (i >= step_start)
                i = step_start - i + 2 * step_count;

        step_start -= step_count;
    }

    // build the return string
    std::string retval;
    for (auto i : indices)
        retval += seed[i];
    return retval;
}

int main()
{
    std::ifstream file("input.txt");
    std::string seed_colon = "Seed:", password = "Password", start_colon = "start:", length_colon = "length:", seed;
    auto start = 0, length = 0;

    file >> seed_colon >> seed >> password >> start_colon >> start >> password >> length_colon >> length;

    auto part1 = solve(seed, start, length);
    auto part2 = solve(seed, 100'000'000'000'000ULL + start, length);

    std::cout << "Part One: " << part1 << std::endl;
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == "krbknbpwkngqpwkr");
    assert(part2 == "bgqkwkrbgqpwnkrb");
    return 0;
}
