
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

std::vector<std::pair<std::string, size_t>> test_data2 = { { "#...#\n"
                                                             ".....\n"
                                                             ".....\n"
                                                             ".....\n"
                                                             "#...#\n",
                                                             1 },
                                                           { ".#...\n"
                                                             "....#\n"
                                                             ".....\n"
                                                             "#....\n"
                                                             "...#.\n",
                                                             1 },
                                                           { "..#..\n"
                                                             ".....\n"
                                                             "#...#\n"
                                                             ".....\n"
                                                             "..#..\n",
                                                             1 },
                                                           { "....#..\n"
                                                             ".......\n"
                                                             "#......\n"
                                                             ".......\n"
                                                             "......#\n"
                                                             ".......\n"
                                                             "..#....\n",
                                                             1 },
                                                           { "#..#..#\n"
                                                             ".......\n"
                                                             ".......\n"
                                                             "#..#..#\n"
                                                             ".......\n"
                                                             ".......\n"
                                                             "#..#..#\n",
                                                             6 },
                                                           { "..#....\n"
                                                             "....#..\n"
                                                             ".#....#\n"
                                                             "...#...\n"
                                                             "#....#.\n"
                                                             "..#....\n"
                                                             "....#..\n",
                                                             6 },
                                                           { "#.###\n"
                                                             ".##.#\n"
                                                             "##.##\n"
                                                             ".#.#.\n"
                                                             ".##.#\n",
                                                             5 },
                                                           { ".##..\n"
                                                             ".##.#\n"
                                                             ".....\n"
                                                             "#.##.\n"
                                                             "..##.\n",
                                                             2 },
                                                           { "#######\n"
                                                             "#######\n"
                                                             "#######\n"
                                                             "#######\n"
                                                             "#######\n"
                                                             "#######\n"
                                                             "#######\n",
                                                             196 }

};

using coord_t = coord_util::basic_coord<int>;
using map_t   = std::map<coord_t, char>;

coord_t& rotate(coord_t& c)
{
    auto temp_x = c.x;
    c.x         = c.y;
    c.y         = temp_x * -1;
    return c;
}

map_t read_map(std::istream& is)
{
    map_t result;
    std::string line;
    int y = 0;
    while (std::getline(is, line))
    {
        for (int x = 0; x < static_cast<int>(line.size()); ++x)
        {
            result[{ x, y }] = line[x];
        }
        ++y;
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
        // look for an edge:
        auto begin_search = origin + coord_t{ 1, 0 };
        auto incrementer  = make_incrementer(upper_bound, begin_search);
        for (auto x_cand = begin_search; within_limit(x_cand, upper_bound); incrementer(x_cand))
        {
            if (tree_map.at(x_cand) != '#')
            {
                continue;
            }
            // we got an edge, now apply the edge_vector another two times to check for trees
            auto edge_vector = x_cand - origin;
            bool is_box      = true;
            for (auto cand = x_cand + rotate(edge_vector); cand != origin; cand += rotate(edge_vector))
            {
                if (!within_limit(cand, upper_bound) || !within_limit(coord_t{ -1, -1 }, cand) ||
                    tree_map.at(cand) != '#')
                {
                    is_box = false;
                    break;
                }
            }
            if (is_box)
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

    for (auto&& test_datum : test_data2)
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
