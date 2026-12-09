#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <set>
#include <cassert>

std::map<int, std::vector<int>> adj;

bool vector_contains(std::vector<int> &v, int x)
{
    for (auto i : v)
        if (i == x)
            return true;

    return false;
}

void prune_outers(std::vector<int> &outers)
{
    for (auto out : outers) // loop through each border one
    {
        for (auto i : adj[out]) // loop through adj to this border one
        {
            // Remove from vector idiom
            auto it = std::find(adj[i].begin(), adj[i].end(), out); // Find element with value 3
            if (it != adj[i].end())
                adj[i].erase(it);
        }

        adj.erase(out);
    }
}

auto do_part1(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;
    int n, m;
    char dash = '-', comma = ',';

    while (file >> line)
    {
        std::istringstream iss(line);
        iss >> n >> dash;

        while (iss >> m)
        {
            adj[n].push_back(m);
            adj[m].push_back(n);
            iss >> comma;
        }
    }

    std::vector<int> outers;
    for (;;)
    {
        outers.clear();

        for (auto i : adj)
        {
            if (i.second.size() < 4)
                outers.push_back(i.first);
        }

        if (outers.size() == 1)
            return outers[0];

        prune_outers(outers);
    }
}

int find_common_neighbor(int a, int b)
{
    for (auto i : adj[a])
        if (vector_contains(adj[b], i))
            return i;

    return -1;
}

int get_unused_neighbor(int a, const std::set<int> &used)
{
    for (auto i : adj[a])
        if (used.find(i) == used.end())
            return i;
    return -1;
}

void rotate_grid(std::vector<std::vector<int>> &grid)
{
    const std::size_t size = grid.size();

    assert(size > 0);

    for (const auto &row : grid)
        assert(row.size() == size);

    // Transpose the square matrix.
    for (std::size_t row = 0; row < size; ++row)
    {
        for (std::size_t col = row + 1; col < size; ++col)
            std::swap(grid[row][col], grid[col][row]);
    }

    // Reverse each row to produce a clockwise rotation.
    for (auto &row : grid)
        std::reverse(row.begin(), row.end());
}

// NOTE: This returns x,y cartesian coordinates, not row,col
auto find_in_grid(const std::vector<std::vector<int>> &grid, int value)
{
    for (auto row = 0; row < grid.size(); ++row)
        for (auto col = 0; col < grid[row].size(); ++col)
            if (grid[row][col] == value)
                return std::make_pair(col, row);

    return std::make_pair(-1, -1);
}

auto do_part2(const std::string &filename)
{
    adj.clear();

    std::ifstream file(filename);
    std::string line;
    int n, m;
    char dash = '-', comma = ',';

    while (file >> line)
    {
        std::istringstream iss(line);
        iss >> n >> dash;

        while (iss >> m)
        {
            adj[n].push_back(m);
            adj[m].push_back(n);
            iss >> comma;
        }
    }

    std::vector<std::vector<int>> grid; // corner pieces 61, 178, 427, 772
    std::set<int> used;

    // find arbitrary corner and walk the top edge (each has 3 adj, next corner has 2)
    int curr = -1;
    for (auto i : adj)
        if (i.second.size() == 2)
        {
            curr = i.first;
            break;
        }

    // add corner
    grid.push_back(std::vector<int>());
    grid.back().push_back(curr);
    used.insert(curr);

    // walk the top edge - one will have 3 neighbors (next top edge) and one will have 4 neighbors (piece below), a neighbor with 2 is the next corner
    int prev = -1;
    for (;;)
    {
        // set next to a neighbor that isn't curr again and that has <4 neighbors itself
        int next = -1;

        if (adj[adj[curr][0]].size() < 4 && adj[curr][0] != prev)
            next = adj[curr][0];
        else if (adj[adj[curr][1]].size() < 4 && adj[curr][1] != prev)
            next = adj[curr][1];
        else if (adj[adj[curr][2]].size() < 4 && adj[curr][2] != prev)
            next = adj[curr][2];

        prev = curr;
        curr = next;
        grid.back().push_back(curr);
        used.insert(curr);

        if (adj[curr].size() == 2)
            break;
    }

    // build each row from the row above it
    while (used.size() < adj.size())
    {
        std::vector<int> next_row;
        for (auto i : grid.back())
        {
            auto temp = get_unused_neighbor(i, used);
            assert(temp != -1);
            next_row.push_back(temp);
            used.insert(temp);
        }
        grid.push_back(next_row);
    }

    int part1 = grid[grid.size() / 2][grid[0].size() / 2]; // TODO: Eliminate naive way in part1 code and just use this

    // for part two, check all 8 orientations of the grid to find the correct one
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            auto loc1 = find_in_grid(grid, 1), loc2 = find_in_grid(grid, 2), loc3 = find_in_grid(grid, 3);
            auto loc2026 = find_in_grid(grid, 2026);

            if (loc2.first - loc1.first == 29 - 47 && loc2.second - loc1.second == 59 - 30 && loc3.first - loc1.first == 56 - 47 && loc3.second - loc1.second == 35 - 30)
            {
                auto x_offset = 47 - loc1.first, y_offset = 30 - loc1.second;
                return std::make_pair(loc2026.first + x_offset, loc2026.second + y_offset);
            }

            rotate_grid(grid);
        }

        std::reverse(grid.begin(), grid.end()); // flip rows
    }

    return std::make_pair(-1, -1);
}

int main()
{
    auto part1 = do_part1("input.txt");
    std::cout << "Part One: " << part1 << std::endl; // 

    auto part2 = do_part2("input.txt");
    std::cout << "Part Two: " << part2.first << "," << part2.second << std::endl; // 

    assert(part1 == 827);
    assert(part2 == std::make_pair(43, 36));
    return 0;
}
