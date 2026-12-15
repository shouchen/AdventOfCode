#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <cassert>
#include <matrix.hpp>

struct Pos
{
    int x = 0, y = 0;
};

struct Instruction
{
    enum { At, From, Between } op = At;

    Pos at_pos{ 0, 0 }, from_pos{ 0, 0 };
    std::string at_label, from_label;
    std::string between_a_label, between_b_label;
};

using Instructions = std::multimap<std::string, struct Instruction>;
using R = rational<long long>;

auto read_input(const std::string &filename)
{
    std::ifstream file(filename);
    std::string label, is, temp, and_, from;
    auto comma = ',';
    Instructions retval;

    while (file >> label >> is >> temp)
    {
        Instruction in;

        if (temp == "at")
        {
            in.op = Instruction::At;
            file >> in.at_pos.x >> comma >> in.at_pos.y;
        }
        else if (temp == "between")
        {
            in.op = Instruction::Between;
            file >> in.between_a_label >> and_ >> in.between_b_label;
        }
        else
        {
            in.op = Instruction::From;
            std::istringstream iss(temp);

            iss >> in.from_pos.x >> comma >> in.from_pos.y;
            file >> from >> in.from_label;
        }
        retval.emplace(label, in);
    }

    return retval;
}

auto solve(const Instructions &instructions)
{
    // Build an index all labels, not all of which appear on lhs of instructions
    std::map<std::string, int> label_index_map;

    for (auto &[label, ins] : instructions)
    {
        label_index_map.try_emplace(label, int(label_index_map.size()));

        if (ins.op == Instruction::From)
        {
            label_index_map.try_emplace(ins.from_label, int(label_index_map.size()));
        }
        else if (ins.op == Instruction::Between)
        {
            label_index_map.try_emplace(ins.between_a_label, int(label_index_map.size()));
            label_index_map.try_emplace(ins.between_b_label, int(label_index_map.size()));
        }
    }

    // Set up matrices to solves the system of linear equations (first for all the x values, then the y ones)
    auto rows = int(instructions.size()), cols = int(label_index_map.size()), r = 0;

    matrix<R> m(rows, cols);
    std::vector<R> bx(rows);
    std::vector<R> by(rows);

    for (const auto &[label, ins] : instructions)
    {
        auto i = label_index_map.at(label);

        switch (ins.op)
        {
        case Instruction::At:
            // p = (x, y)
            m(r, i) = 1;
            bx[r] = ins.at_pos.x;
            by[r] = ins.at_pos.y;
            break;

        case Instruction::From:
            // p = q + (dx, dy)
            // p - q = (dx, dy)
            m(r, i) += 1;
            m(r, label_index_map.at(ins.from_label)) -= 1;
            bx[r] = ins.from_pos.x;
            by[r] = ins.from_pos.y;
            break;

        case Instruction::Between:
            // p = (q + r) / 2
            // 2p - q - r = 0
            m(r, i) += 2;
            m(r, label_index_map.at(ins.between_a_label)) -= 1;
            m(r, label_index_map.at(ins.between_b_label)) -= 1;
            break;
        }

        r++;
    }

    auto aug_x = augment(m, bx), aug_y = augment(m, by);

    rref(aug_x);
    rref(aug_y);

    auto sx = extract_solution(aug_x), sy = extract_solution(aug_y);
    auto shovel = label_index_map.find("SHOVEL"), x = label_index_map.find("X");

    std::ostringstream oss1, oss2;
    oss1 << (sx.particular[shovel->second].num / sx.particular[shovel->second].den) << "," << (sy.particular[shovel->second].num / sy.particular[shovel->second].den);
    oss2 << (sx.particular[x->second].num / sx.particular[x->second].den) << "," << (sy.particular[x->second].num / sy.particular[x->second].den);

    return std::make_pair(oss1.str(), oss2.str());
}

int main()
{
    auto instructions = read_input("input.txt");
    auto ans = solve(instructions);

    std::cout << "Part One: " << ans.first << std::endl;
    std::cout << "Part Two: " << ans.second << std::endl;

    assert(ans.first == "14500,16325");
    assert(ans.second == "19344,15159");
    return 0;
}