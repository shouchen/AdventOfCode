#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <cassert>

//enum DescType
//{
//    Absolute, Relative, Between
//};
//
//struct Where
//{
//    DescType descType = Absolute;
//    int x = 0, y = 0; // may be computed late - can be abs or relative
//    std::string ref1 = "", ref2 = "";
//};
//
//std::map<std::string, Where> locs; // locations of each for part1
//
//bool resolve_absolute_coords(const std::string &label)
//{
//    bool temp = false;
//
//    // The below use recursion to convert to absolute coordinates.
//    Where where = locs[label];
//    switch (where.descType)
//    {
//        case Absolute:
//            return true;
//        case Relative:
//            assert(where.ref1.length());
//            temp = resolve_absolute_coords(where.ref1);
//            assert(temp);
//            locs[label] = { Absolute, where.x + locs[where.ref1].x, where.y + locs[where.ref1].y };
//            assert(locs[label].x >= 0);
//            assert(locs[label].y >= 0);
//            return true;
//        case Between:
//            assert(where.ref1.length());
//            temp = resolve_absolute_coords(where.ref1);
//            assert(temp);
//            assert(where.ref2.length());
//            temp = resolve_absolute_coords(where.ref2);
//            assert(temp);
//            locs[label] = { Absolute, (locs[where.ref1].x + locs[where.ref2].x) / 2, (locs[where.ref1].y + locs[where.ref2].y)/2 };
//            assert(locs[label].x >= 0);
//            assert(locs[label].y >= 0);
//            return true;
//        default:
//            assert(false);
//            return false;
//    }
//}
//
//auto do_part1(const std::string &filename, const std::string &target)
//{
//    std::ifstream file(filename);
//    std::string line, label, is, temp, and_, label1, label2, from;
//    int x, y;
//    char comma;
//
//    while (file >> label >> is >> temp)
//    {
//        if (temp == "at")
//        {
//            file >> temp;
//            std::istringstream iss(temp);
//            iss >> x >> comma >> y;
//            locs[label] = { Absolute, x, y, "", "" };
//            assert(comma == ',');
//        }
//        else if (temp == "between")
//        {
//            file >> label1 >> and_ >> label2;
//            locs[label] = { Between, 0, 0, label1 , label2 };
//            assert(and_ == "and");
//        }
//        else
//        {
//            std::istringstream iss(temp);
//            iss >> x >> comma >> y;
//            file >> from >> label1;
//            locs[label] = { Relative, x, y, label1, "" };
//            assert(from == "from");
//        }
//    }
//
//    auto tmp = resolve_absolute_coords(target);
//
//    if (tmp)
//    {
//        std::ostringstream oss;
//        oss << locs[target].x << "," << locs[target].y;
//        return oss.str();
//    }
//    
//    return std::string("-1,-1");
//}

std::map<std::string, std::pair<int, int>> locs2; // locations of each for part2

int debug = 0;
auto do_pass(const std::string &filename, const std::string &target)
{
    std::cout << "doing pass " << ++debug << std::endl;

    std::ifstream file(filename);
    std::string line, label, is, temp, and_, label1, label2, from;
    int x, y;
    char comma;
    bool did_something = false;

    while (file >> label >> is >> temp)
    {
        if (temp == "at")
        {
            file >> temp;
            std::istringstream iss(temp);
            iss >> x >> comma >> y;
            assert(comma == ',');
            auto loc = std::make_pair(x, y);
            if (label == target)
                return loc;

            if (!locs2.contains(label))
            {
                locs2[label] = loc;
                did_something = true;
            }
        }
        else if (temp == "between")
        {
            file >> label1 >> and_ >> label2;
            assert(and_ == "and");

            bool label_known = locs2.contains(label), label1_known = locs2.contains(label1), label2_known = locs2.contains(label2);

            if (!label_known && label1_known && label2_known)
            {
                auto loc = std::make_pair((locs2[label1].first + locs2[label2].first) / 2, (locs2[label1].second + locs2[label2].second) / 2);
                if (label == target)
                    return loc;

                if (!locs2.contains(label))
                {
                    locs2[label] = loc;
                    did_something = true;
                }
            }
            else if (!label1_known && label_known && label2_known)
            {
                auto loc = std::make_pair(2 * locs2[label].first - locs2[label2].first, 2 * locs2[label].second - locs2[label2].second);
                if (label1 == target)
                    return loc;

                if (!locs2.contains(label1))
                {
                    locs2[label1] = loc;
                    did_something = true;
                }
            }
            else if (!label2_known && label_known && label1_known)
            {
                auto loc = std::make_pair(2 * locs2[label].first - locs2[label1].first, 2 * locs2[label].second - locs2[label1].second);
                if (label2 == target)
                    return loc;

                if (!locs2.contains(label2))
                {
                    locs2[label2] = loc;
                    did_something = true;
                }
            }
        }
        else // this is a relative instruction
        {
            std::istringstream iss(temp);
            iss >> x >> comma >> y;
            file >> from >> label1;
            assert(from == "from");
            bool label_known = locs2.contains(label), label1_known = locs2.contains(label1);

            if (!locs2.contains(label) && locs2.contains(label1))
            {
                auto loc = std::make_pair(locs2[label1].first + x, locs2[label1].second + y);
                if (label == target)
                    return loc;

                if (!locs2.contains(label))
                {
                    locs2[label] = loc;
                    did_something = true;
                }
            }
            else if (locs2.contains(label) && !locs2.contains(label1))
            {
                auto loc = std::make_pair(locs2[label].first - x, locs2[label].second - y);
                if (label1 == target)
                    return loc;

                if (!locs2.contains(label1))
                {
                    locs2[label1] = loc;
                    did_something = true;
                }
            }
        }
    }

    std::cout << "count = " << locs2.size() << std::endl;
    assert(did_something);
    return std::make_pair( -1, -1 );
}

auto do_part(const std::string &filename, const std::string &target)
{
    std::pair<int, int> loc = std::make_pair(-1, -1);
    while (loc.first == -1)
        loc = do_pass(filename, target);

    std::ostringstream oss;
    oss << loc.first << "," << loc.second;
    return oss.str();
}

int main()
{
    auto part1 = do_part("input.txt", "SHOVEL");
    std::cout << "Part One: " << part1 << std::endl; // 

    auto part2 = do_part("input.txt", "X");
    std::cout << "Part Two: " << part2 << std::endl; // 

    //assert(part1 == "14500,16325");
    //assert(part2 == );  // -83,30 isn't right
    return 0;
}
