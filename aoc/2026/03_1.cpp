
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <unordered_map>
#include <vector>

std::vector<std::pair<std::string, size_t>> test_data = { { "#...#\n"
                                                            ".....\n"
                                                            ".....\n"
                                                            ".....\n"
                                                            "#...#\n",
                                                            1 },
                                                          { ".#..#\n"
                                                            ".....\n"
                                                            ".....\n"
                                                            ".#..#\n"
                                                            ".....\n",
                                                            1 },
                                                          { ".....\n"
                                                            ".....\n"
                                                            ".##..\n"
                                                            ".##..\n"
                                                            ".....\n",
                                                            1 },
                                                          { "#.###\n"
                                                            ".##.#\n"
                                                            "##.##\n"
                                                            ".#.#.\n"
                                                            ".##.#\n",
                                                            1 },
                                                          { "#..#\n"
                                                            ".##.\n"
                                                            ".##.\n"
                                                            "#..#\n",
                                                            2 },
                                                          { "#...#\n"
                                                            ".....\n"
                                                            "..#.#\n"
                                                            ".....\n"
                                                            "#.#.#\n",
                                                            2 },
                                                          { "#...#..\n"
                                                            ".......\n"
                                                            "..#...#\n"
                                                            ".......\n"
                                                            "#...#..\n"
                                                            ".......\n"
                                                            "..#...#\n",
                                                            2 },
                                                          { ".##..\n"
                                                            ".##.#\n"
                                                            ".....\n"
                                                            "#.##.\n"
                                                            "..##.\n",
                                                            2 },
                                                          { "#.#.#\n"
                                                            ".....\n"
                                                            "#.#.#\n"
                                                            ".....\n"
                                                            "#.#.#\n",
                                                            5 },
                                                          { "#####\n"
                                                            "#####\n"
                                                            "#####\n"
                                                            "#####\n"
                                                            "#####\n",
                                                            30 }

};

using coord_t = coord_util::basic_coord<size_t>;
using map_t   = std::map<coord_t, char>;

map_t read_map(std::istream& is)
{
    map_t result;
    std::string line;
    size_t y = 0;
    while (std::getline(is, line))
    {
        for (size_t x = 0; x < line.size(); ++x)
        {
            result[{ x, y }] = line[x];
        }
        ++y;
    }
    return result;
}
size_t count_rectangles(const map_t& tree_map)
{
    auto result      = 0;
    auto upper_bound = std::prev(tree_map.end())->first + coord_t{ 1, 1 };
    for (auto&& tile : tree_map)
    {
        auto origin = tile.first;
        if (tile.second != '#')
        {
            continue;
        }
        // look for a horizontal edge:
        for (auto x = origin.x + 1; x < upper_bound.x; ++x)
        {
            if (tree_map.at(coord_t{ x, origin.y }) != '#')
            {
                continue;
            }
            // got an edge between {origin.x, origin.y}...{x, origin.y}
            // look for a vertical edge:
            for (auto y = origin.y + 1; y < upper_bound.y; ++y)
            {
                if (tree_map.at(coord_t{ origin.x, y }) != '#')
                {
                    continue;
                }
                // got an edge between {origin.x, origin.y}...{origin.x, y}
                // if { x, y } is also a tree, we have a box
                if (tree_map.at(coord_t{ x, y }) == '#')
                {
                    ++result;
                }
            }
        }
    }

    return result;
}

size_t count_squares(const map_t& tree_map)
{
    auto result      = 0;
    auto upper_bound = std::prev(tree_map.end())->first + coord_t{ 1, 1 };
    for (auto&& tile : tree_map)
    {
        auto origin = tile.first;
        if (tile.second != '#')
        {
            continue;
        }
        // look for a horizontal edge:
        for (auto x_cand = origin.x + 1; x_cand < upper_bound.x; ++x_cand)
        {
            if (tree_map.at(coord_t{ x_cand, origin.y }) != '#')
            {
                continue;
            }
            // got an edge between {origin.x, origin.y}...{x_cand, origin.y}
            // look for a vertical edge:
            auto side_dist = x_cand - origin.x;
            auto y_cand    = origin.y + side_dist;
            if (y_cand >= upper_bound.y || tree_map.at(coord_t{ origin.x, y_cand }) != '#')
            {
                continue;
            }
            // got an edge between {origin.x, origin.y}...{origin.x, y_cand}
            // if { x_cand, y_cand } is also a tree, we have a box
            if (tree_map.at(coord_t{ x_cand, y_cand }) == '#')
            {
                ++result;
            }
        }
    }

    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/03_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    for (auto&& test_datum : test_data)
    {
        std::stringstream test_input(test_datum.first);
        auto tree_map = read_map(test_input);
        auto result   = count_squares(tree_map);
        std::cout << "expected: " << test_datum.second << ", result: " << result << std::endl;
    }

    auto tree_map = read_map(input);
    auto result   = count_squares(tree_map);
    std::cout << "result: " << result << std::endl;

    return 0;
}
