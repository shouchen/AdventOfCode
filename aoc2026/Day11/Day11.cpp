#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <optional>
#include <cassert>

struct Instruction
{
    char op = ' ';
    char condition = ' ';
    std::optional<long long> a{}, b{}, c{};
};

using Instructions = std::vector<Instruction>;

auto read_data(const std::string &filename)
{
    Instructions ret;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string acc, op1, op2, if_;
        auto equals = '=', op = '+', cond_op = '<';
        auto cond_val = 0LL;
        Instruction in;

        iss >> acc >> equals >> op1 >> in.op >> op2;

        if (op1 != "acc") in.a = std::stoll(op1);
        if (op2 != "acc") in.b = std::stoll(op2);

        if (iss >> if_ >> acc >> in.condition >> cond_val)
            in.c = cond_val;

        ret.push_back(in);
    }

    return ret;
}

auto do_part1(const Instructions &instructions)
{
    auto acc = 2026LL;

    for (auto &in : instructions)
        if (in.condition == ' ' ||
            ((in.condition == '<') && acc < in.c) || ((in.condition == '>') && acc > in.c))
        {
            auto a = in.a.value_or(acc), b = in.b.value_or(acc);
            acc = (in.op == '+') ? (a + b) : (a - b);
        }

    return acc;
}

constexpr auto range_min = std::numeric_limits<long long>::min(), range_max = std::numeric_limits<long long>::max();

struct Interval
{
    long long low = 0, high = 0;
    unsigned long long count = 1;

    Interval intersect(long long lower, long long upper) const
    {
        return { std::max(low, lower), std::min(high, upper), count };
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

auto do_part2(const Instructions &instructions)
{
    std::vector<Interval> intervals{ { range_min, range_max } };

    for (auto &ins : instructions)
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
            if (ins.condition == '<')
            {
                record_interval(r.intersect(*ins.c, range_max));
                if (*ins.c == range_min)
                    continue;

                r = r.intersect(range_min, *ins.c - 1);
            }
            else if (ins.condition == '>')
            {
                record_interval(r.intersect(range_min, *ins.c));
                if (*ins.c == range_max)
                    continue;

                r = r.intersect(*ins.c + 1, range_max);
            }

            auto new_interval = (ins.op == '+')
                ? (r + (ins.a ? *ins.a : *ins.b))
                : (ins.a ? (*ins.a - r) : (r - *ins.b));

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
        if (interval.low <= 2026 && 2026 <= interval.high)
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
