
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string test_string =
    "7-8\n"
    "6-9,8\n"
    "1-4,6\n"
    "5-7,6,2\n"
    "9-2,4\n"
    "3-1\n"
    "8-3\n";

using manual_t = std::map<size_t, std::set<size_t>>;
using coord_t  = coord_util::basic_coord<int>;
using map_t    = std::map<coord_t, size_t>;

manual_t read_input(std::istream& is)
{
    manual_t result;
    std::string line;
    while (std::getline(is, line))
    {
        auto id = 0;
        sscanf(line.c_str(), "%d-", &id);
        auto delim_pos    = std::find(line.begin(), line.end(), '-');
        auto connected_id = 0;
        while (delim_pos != line.end() && sscanf(&*std::next(delim_pos), "%d,", &connected_id) == 1)
        {
            result[id].insert(connected_id);
            result[connected_id].insert(id);
            delim_pos = std::find(std::next(delim_pos), line.end(), ',');
        }
    }
    return result;
}

size_t find_centre(const manual_t& manual)
{
    manual_t corners;
    manual_t edges;
    manual_t interiors;
    for (auto&& light : manual)
    {
        auto c = light.second.size();
        if (c == 2)
        {
            corners.insert(light);
        }
        else if (c == 3)
        {
            edges.insert(light);
        }
        else
        {
            interiors.insert(light);
        }
    }

    map_t map;
    auto prev = map[coord_t{ 0, 0 }] = corners.extract(corners.begin()).key();
    auto x                           = 0;
    // keep filling out the top horizontal line
    bool keep_filling = true;
    while (keep_filling)
    {
        keep_filling = false;
        for (auto it = edges.begin(); it != edges.end(); /*noop*/)
        {
            auto curr = it++;
            if (curr->second.find(prev) != curr->second.end())
            {
                map[coord_t{ ++x, 0 }] = curr->first;
                prev                   = curr->first;
                edges.erase(curr);
                keep_filling = true;
                break;
            }
        }
    }
    // and the top right corner
    for (auto it = corners.begin(); it != corners.end(); /*noop*/)
    {
        auto curr = it++;
        if (curr->second.find(prev) != curr->second.end())
        {
            map[coord_t{ ++x, 0 }] = curr->first;
            prev                   = curr->first;
            corners.erase(curr);
            break;
        }
    }

    prev   = map[coord_t{ 0, 0 }];
    auto y = 0;
    // keep filling out the left vertical line
    keep_filling = true;
    while (keep_filling)
    {
        keep_filling = false;
        for (auto it = edges.begin(); it != edges.end(); /*noop*/)
        {
            auto curr = it++;
            if (curr->second.find(prev) != curr->second.end())
            {
                map[coord_t{ 0, ++y }] = curr->first;
                prev                   = curr->first;
                edges.erase(curr);
                keep_filling = true;
                break;
            }
        }
    }
    // and the bottom left corner
    for (auto it = corners.begin(); it != corners.end(); /*noop*/)
    {
        auto curr = it++;
        if (curr->second.find(prev) != curr->second.end())
        {
            map[coord_t{ 0, ++y }] = curr->first;
            prev                   = curr->first;
            corners.erase(curr);
            break;
        }
    }
    // now can fill in all the interiors using the value above and left
    interiors.insert(corners.begin(), corners.end());
    interiors.insert(edges.begin(), edges.end());
    auto upper_limit    = coord_t{ x, y };
    auto centre_pos     = coord_t{ upper_limit.x / 2, upper_limit.y / 2 };
    auto interior_begin = coord_t{ 1, 1 };
    auto incrementer    = make_incrementer(upper_limit, interior_begin);
    for (auto pos = interior_begin; within_limit(pos, upper_limit); incrementer(pos))
    {
        auto above_pos = pos + coord_t{ 0, -1 };
        auto left_pos  = pos + coord_t{ -1, 0 };
        for (auto it = interiors.begin(); it != interiors.end(); /*noop*/)
        {
            auto curr = it++;
            if (curr->second.find(map[above_pos]) != curr->second.end() &&
                curr->second.find(map[left_pos]) != curr->second.end())
            {
                map[pos] = curr->first;
                prev     = curr->first;
                interiors.erase(curr);
                if (pos == centre_pos)
                {
                    return prev;
                }
                break;
            }
        }
    }
    return 0;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/06_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    std::stringstream test_input(test_string);
    auto test_result = find_centre(read_input(test_input));
    std::cout << "test_result: " << test_result << std::endl;

    auto result = find_centre(read_input(input));
    std::cout << "result: " << result << std::endl;
    return 0;
}
