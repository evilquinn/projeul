
#include <algorithm>
#include <aoc/path_def.hpp>
#include <cmath>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

#include "../coord.hpp"

/**
 * part 1:
 *
 *
 *
 *
 *
 */

std::string test_string =
    "7,1\n"
    "11,1\n"
    "11,7\n"
    "9,7\n"
    "9,5\n"
    "2,5\n"
    "2,3\n"
    "7,3\n";

using value_t      = int;
using coord_t      = coord_util::basic_coord<value_t>;
using map_t        = std::vector<coord_t>;
using rectangles_t = std::map<size_t, std::pair<coord_t, coord_t>>;

map_t read_tiles(std::istream& is)
{
    map_t result;
    std::string line;
    while (std::getline(is, line))
    {
        coord_t tile;
        std::sscanf(line.c_str(), "%d,%d", &tile.x, &tile.y);
        result.push_back(tile);
    }
    return result;
}

rectangles_t determine_rectangles(const map_t& map)
{
    rectangles_t result;
    for (size_t p = 0; p < map.size(); ++p)
    {
        for (size_t q = p + 1; q < map.size(); ++q)
        {
            coord_t dist{ abs(map.at(p).x - map.at(q).x), abs(map.at(p).y - map.at(q).y) };
            dist += coord_t{ 1, 1 };
            size_t area = dist.x;
            area *= dist.y;
            result[area] = std::make_pair(map.at(p), map.at(q));
        }
    }
    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/09_input.txt");
    std::ifstream ifs(input_path);
    if (!ifs)
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));

    std::istringstream iss(test_string);

    auto tiles = read_tiles(ifs);
    auto rectangles = determine_rectangles(tiles);
    auto result = std::prev(rectangles.end())->first;
    std::cout << "result: " << result << std::endl;

    std::cout << "hello" << std::endl;

    return 0;
}
