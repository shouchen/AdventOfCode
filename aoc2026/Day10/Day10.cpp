#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <unordered_map>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <cassert>

using Grid = std::vector<std::string>;
using Coords = std::pair<int, int>;
using State = std::vector<Coords>;

const std::map<char, std::pair<int, int>> directions =
{
    {'R', {0, 1}}, {'D', {1, 0}}, {'L', {0, -1}}, {'U', {-1, 0}}
};

auto min_cost_to_shelter(const Grid &grid, int row, int col)
{
    struct State
    {
        int row, col, len;
        std::set<std::pair<int, int>> visited;
    };

    std::set<std::pair<int, int>> vv;
    vv.insert({ row, col });

    std::queue<State> q;
    q.push({ row, col, 0, vv});

    while (!q.empty())
    {
        row = q.front().row, col = q.front().col;
        auto len = q.front().len;
        auto v = q.front().visited;
        q.pop();

        if (grid[row][col] == 'S')
            return len;

        v.insert({ row, col });

        if (grid[row - 1][col] != '#' && v.find({ row - 1, col}) == v.end())
            q.push({ row - 1, col, len + 1, v});
        if (grid[row + 1][col] != '#' && v.find({ row + 1, col }) == v.end())
            q.push({ row + 1, col, len + 1, v });
        if (grid[row][col - 1] != '#' && v.find({ row, col - 1 }) == v.end())
            q.push({ row, col - 1, len + 1, v});
        if (grid[row][col + 1] != '#' && v.find({ row, col + 1 }) == v.end())
            q.push({ row, col + 1, len + 1, v});
    }

    return -1;
}

auto process_grid(std::ifstream &file)
{
    Grid grid;
    std::string line;
    unsigned cost = 0;

    while (std::getline(file, line) && line.length())
        grid.push_back(line);

    for (auto row = 0; row < grid.size(); row++)
        for (auto col = 0; col < grid[row].size(); col++)
            if (grid[row][col] == '@')
                cost += min_cost_to_shelter(grid, row, col);

    return cost;
}

auto do_part1(const std::string &filename)
{
    std::ifstream file("input.txt");
    auto product = 1ULL;

    while (!file.eof())
        product *= process_grid(file);

    return product;
}

auto find_robots_or_shelters(const Grid &grid, char target)
{
    std::vector<Coords> starts;

    for (auto i = 0; i < grid.size(); i++)
        for (auto j = 0; j < grid[i].size(); j++)
            if (grid[i][j] == target)
                starts.push_back({ i, j });

    return starts;
}

auto check_all_shelters(const Grid &grid, const std::vector<Coords> &current)
{
    for (const auto &[x, y] : current)
        if (grid[x][y] != 'S')
            return false;

    return true;
}

// TODO: merge this code with min_cost_to_shelter
auto calculate_distance_to_shelter(const Grid &grid, const Coords &start, std::map<Coords, unsigned long long> &distances)
{
    std::queue<Coords> q;
    q.push(start);

    std::map<Coords, bool> visited;
    visited[start] = true;
    distances[start] = 0;

    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();

        if (grid[x][y] == '#')
            continue;

        for (const auto &[direction, delta] : directions)
        {
            auto newX = x + delta.first, newY = y + delta.second;

            if (newX < 0 || newX >= grid.size() || newY < 0 || newY >= grid[0].size())
                continue;

            if (grid[newX][newY] == '#')
                continue;

            if (visited[std::make_pair(newX, newY)])
                continue;

            q.push({ newX, newY });
            visited[std::make_pair(newX, newY)] = true;
            distances[std::make_pair(newX, newY)] = distances[std::make_pair(x, y)] + 1;
        }
    }
}

auto heuristic(const std::map<Coords, unsigned long long> &distances, const State &state)
{
    auto totalDistance = 0ULL;

    for (const auto &position : state)
        totalDistance += distances.at(position);

    return (totalDistance + state.size() - 1) / state.size();
}

auto find_shortest_broadcast(const Grid &grid, std::vector<Coords> &starts)
{
    struct Node
    {
        State positions;
        unsigned long long g, f;
    };

    struct Compare
    {
        auto operator()(const Node &lhs, const Node &rhs) const
        {
            if (lhs.f != rhs.f)
                return lhs.f > rhs.f;

            return lhs.g < rhs.g;
        }
    };

    struct StateHash
    {
        auto operator()(const State &state) const
        {
            auto seed = 0ULL;

            for (const auto &[x, y] : state)
            {
                seed ^= std::hash<int>{}(x)+0x9e3779b9 + (seed << 6) + (seed >> 2);
                seed ^= std::hash<int>{}(y)+0x9e3779b9 + (seed << 6) + (seed >> 2);
            }

            return seed;
        }
    };

    std::vector<Coords> shelters = find_robots_or_shelters(grid, 'S');
    std::map<Coords, unsigned long long> distances;

    for (const auto shelter : shelters)
        calculate_distance_to_shelter(grid, shelter, distances);

    std::priority_queue<Node, std::vector<Node>, Compare> pq;
    std::unordered_map<State, unsigned long long, StateHash> bestCost;

    State initial = starts;
    bestCost[initial] = 0;
    pq.push({ initial, 0, heuristic(distances, initial) });

    while (!pq.empty())
    {
        auto current = pq.top();
        pq.pop();

        auto it = bestCost.find(current.positions);
        if (it == bestCost.end() || current.g != it->second) 
            continue;

        if (check_all_shelters(grid, current.positions))
            return current.g;

        for (const auto &[direction, delta] : directions)
        {
            State next;

            for (const auto &[x, y] : current.positions)
            {
                auto next_x = x + delta.first, next_y = y + delta.second;

                if (next_x < 0 || next_x >= grid.size() || next_y < 0 || next_y >= grid[0].size())
                {
                    next.push_back({ x, y });
                    continue;
                }

                if (grid[next_x][next_y] == '#')
                {
                    next.push_back({ x, y });
                    continue;
                }

                next.push_back({ next_x, next_y });
            }

            auto next_g = current.g + 1;

            auto it = bestCost.find(next);
            if (it != bestCost.end() && next_g >= it->second)
                continue;

            auto h = heuristic(distances, next);
            bestCost[next] = next_g;
            pq.push({ next, next_g, next_g + h });
        }
    }

    return UINT64_MAX;
}

auto do_part2(const std::string &filename)
{
    auto product = 1ULL;
    std::string line;

    std::ifstream file(filename);
    while (!file.eof())
    {
        Grid grid;
        while (std::getline(file, line) && line.length())
            grid.push_back(line);

        auto starts = find_robots_or_shelters(grid, '@');
        auto shortest = find_shortest_broadcast(grid, starts);
        product *= shortest;
    }

    return product;
}

int main()
{
    auto part1 = do_part1("input.txt");
    std::cout << "Part One: " << part1 << std::endl;

    auto part2 = do_part2("input.txt");
    std::cout << "Part Two: " << part2 << std::endl;

    assert(part1 == 27845836800);
    assert(part2 == 684968400);
    return 0;
}
