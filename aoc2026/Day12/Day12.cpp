#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <map>
#include <queue>
#include <cassert>

struct Pos { int x = 0, y = 0; };

bool operator<(const Pos &lhs, const Pos &rhs) { return std::pair(lhs.x, lhs.y) < std::pair(rhs.x, rhs.y); }
Pos operator+(const Pos &lhs, const Pos &rhs) { return { lhs.x + rhs.x, lhs.y + rhs.y }; }

const auto num_directions = 4;
const std::array<Pos, num_directions> directions{ { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } } };

struct Grid
{
    std::string tiles; // storing grid as a flat string makes it easier to memoize state
    int width = 0, height = 0;

    auto operator()(Pos pos) const
    {
        return (pos.x < 0 || pos.y < 0 || pos.x >= width || pos.y >= height) ? '#' : tiles[pos.y * width + pos.x];
    }

    std::array<Pos, num_directions> openings() const
    {
        auto midpoint = width / 2, last = width - 1;
        return { { { 0, midpoint }, { midpoint, 0 }, { last, midpoint }, { midpoint, last } } };
    }
};

std::istream &operator>>(std::istream &is, Grid &grid)
{
    do
    {
        std::string line;
        is >> line;

        grid.tiles += line;
        grid.width = int(line.length());
    } while (++grid.height < grid.width);

    return is;
}

struct Room
{
    Grid recursive, mundane;
};

using Rooms = std::map<char, Room>;                              // The collection of rooms indexed by name
using Dists = std::map<std::pair<int, int>, unsigned long long>; // The mundane dist between all pairs of doors in a room
using RoomDists = std::map<char, Dists>;                         // Indexing the above by room names

// BFS: For a given grid (mundane mode), compute the shortest path between all pairs of doors. For both
// test and actual input, one door is always present on every wall and it's always at the wall's midpoint.
auto compute_distances(const Grid &grid)
{
    Dists dists;
    auto openings = grid.openings();

    for (auto from = 0; from < num_directions; from++)
    {
        std::map<Pos, unsigned long long> visited{ { openings[from], 0 } };

        std::queue<Pos> q;
        q.push(openings[from]);

        while (!q.empty())
        {
            auto pos = q.front();
            q.pop();

            for (auto &dir : directions)
            {
                auto next = pos + dir;
                if (grid(next) != '#' && !visited.count(next))
                {
                    visited[next] = visited[pos] + 1;
                    q.push(next);
                }
            }
        }

        for (auto to = 0; to < num_directions; to++)
        {
            auto it = visited.find(openings[to]);
            if (it != visited.end())
                dists[{from, to}] = it->second;
        }
    }

    return dists;
}

// Called iteratively in the expansion of each room. The "lower" parameter carries the results from
// the previous expansion and this function returns the next distances after this single expansion.
auto compute_nested_distances(const Grid &grid, const RoomDists &lower)
{
    using PosState = std::pair<Pos, int>;
    using Node = std::pair<PosState, unsigned long long>;

    Dists dists;
    auto openings = grid.openings();

    for (auto from = 0; from < num_directions; from++)
    {
        PosState start = { openings[from], from };
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> q;
        q.emplace(start, 0);

        std::map<PosState, unsigned long long> visited;

        while (!q.empty())
        {
            auto [state, dist] = q.top();
            q.pop();

            if (visited.count(state))
                continue;

            visited[state] = dist;

            auto [pos, side] = state;
            auto &room = lower.at(grid(pos));

            for (auto exit = 0; exit < num_directions; exit++)
            {
                auto it = room.find({ side, exit });
                if (it != room.end())
                    q.emplace(PosState{ pos, exit }, dist + it->second);
            }

            auto next = pos + directions[side];
            if (lower.count(grid(next)))
                q.emplace(PosState{ next, (side + 2) % 4 }, dist + 1);
        }

        for (auto to = 0; to < num_directions; to++)
        {
            auto it = visited.find({ openings[to], to });
            if (it != visited.end())
                dists[{ from, to }] = it->second;
        }
    }

    return dists;
}

auto solve(const std::string &filename)
{
    std::ifstream file(filename);
    std::string room;
    auto quote = '"', name = ' ', colon = ':';

    Rooms rooms;
    while (file >> room >> quote >> name >> quote >> colon)
        file >> rooms[name].recursive >> rooms[name].mundane;

    RoomDists dists;
    for (auto &[name, room] : rooms)
        dists[name] = compute_distances(room.mundane);

    for (auto depth = 0; depth < 9; depth++)
    {
        RoomDists next_dists;
        for (auto &[name, room] : rooms)
            next_dists[name] = compute_nested_distances(room.recursive, dists);

        dists.swap(next_dists);
    }

    return dists['T'][{ 0, 2 }];
}

int main()
{
    auto part1 = solve("input.txt");
    std::cout << "Part One: " << part1 << std::endl;

    assert(part1 == 882507599436548);
    return 0;
}
