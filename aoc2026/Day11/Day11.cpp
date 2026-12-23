#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <cassert>

struct Instruction
{
    char op = ' ', cond_op = ' ';
    long long val = 0, cond_val = 0;
};

constexpr auto range_min = LLONG_MIN, range_max = LLONG_MAX;

struct Interval
{
    long long low = 0, high = 0;
    unsigned long long count = 1;

    auto intersect(long long lower, long long upper) const
    {
        return Interval{ std::max(low, lower), std::min(high, upper), count };
    }

    auto operator+(long long value) const
    {
        Interval clipped = intersect(value < 0 ? range_min - value : range_min, value > 0 ? range_max - value : range_max);
        return (clipped.low > clipped.high) ? clipped : Interval{ clipped.low + value, clipped.high + value, count };
    }

    auto operator-(long long value) const
    {
        Interval clipped = intersect(value > 0 ? range_min + value : range_min, value < 0 ? range_max + value : range_max);
        return (clipped.low > clipped.high) ? clipped : Interval{ clipped.low - value, clipped.high - value, count };
    }

    friend auto operator-(long long value, Interval interval)
    {
        Interval clipped = interval.intersect(value >= 0 ? value - range_max : range_min, value < 0 ? value - range_min : range_max);
        return (clipped.low > clipped.high) ? clipped : Interval{ value - clipped.high, value - clipped.low, clipped.count };
    }
};

using Instructions = std::vector<Instruction>;

auto read_data(const std::string &filename)
{
    Instructions retval;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string acc, op1, op2, equals, if_;
        Instruction in;

        iss >> acc >> equals >> op1 >> in.op >> op2 >> if_ >> acc >> in.cond_op >> in.cond_val;
        in.val = std::stoll((in.op == '-') ? op1 : op2);
        retval.push_back(in);
    }

    return retval;
}

auto do_part1(const Instructions &instructions)
{
    auto acc = 2026LL;

    for (auto &in : instructions)
        if (in.cond_op == ' ' || ((in.cond_op == '<') && acc < in.cond_val) || ((in.cond_op == '>') && acc > in.cond_val))
            acc = (in.op == '+') ? (acc + in.val) : (in.val - acc);

    return acc;
}

auto do_part2(const Instructions &instructions)
{
    std::vector<Interval> intervals{ { range_min, range_max } };

    for (auto &in : instructions)
    {
        std::map<long long, unsigned long long> count_changes;

        auto record_interval = [&](Interval r)
        {
            if (r.low > r.high)
                return;

            count_changes[r.low] += r.count;
            if (r.high != range_max)
                count_changes[r.high + 1] -= r.count;
        };

        for (Interval r : intervals)
        {
            if (in.cond_op == '<')
            {
                record_interval(r.intersect(in.cond_val, range_max));
                if (in.cond_val == range_min)
                    continue;

                r = r.intersect(range_min, in.cond_val - 1);
            }
            else if (in.cond_op == '>')
            {
                record_interval(r.intersect(range_min, in.cond_val));
                if (in.cond_val == range_max)
                    continue;

                r = r.intersect(in.cond_val + 1, range_max);
            }

            auto new_interval = (in.op == '+') ? (r + in.val) : (in.val - r);
            record_interval(new_interval);
        }

        intervals.clear();

        auto count = 0ULL;
        auto start = range_min;

        for (auto [pos, delta] : count_changes)
            if (delta)
            {
                if (count && start < pos)
                    intervals.push_back({ start, pos - 1, count });

                count += delta;
                start = pos;
            }

        if (count)
            intervals.push_back({ start, range_max, count });
    }

    for (auto &interval : intervals)
        if (interval.low <= 2026 && interval.high >= 2026)
            return interval.count;

    return 0ULL;
}

int main()
{
    auto values = read_data("input.txt");

    auto part1 = do_part1(values);
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = do_part2(values);
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 6410713);
    assert(part2 == 135989496682838);
    return 0;
}
