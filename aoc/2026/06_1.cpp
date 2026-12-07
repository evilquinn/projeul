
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
    auto x                           = 1;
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
                map[coord_t{ x++, 0 }] = curr->first;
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
            map[coord_t{ x++, 0 }] = curr->first;
            prev                   = curr->first;
            corners.erase(curr);
            break;
        }
    }

    prev   = map[coord_t{ 0, 0 }];
    auto y = 1;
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
                map[coord_t{ 0, y++ }] = curr->first;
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
            map[coord_t{ 0, y++ }] = curr->first;
            prev                   = curr->first;
            corners.erase(curr);
            break;
        }
    }
    // now can fill in all the interiors using the value above and left
    size_t result = 0;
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
                    result = prev;
                }
                break;
            }
        }
    }

    //    std::map<size_t, coord_t> aligned = { { 1, coord_t{ 11, 20 } },
    //                                          { 2, coord_t{ 10, 22 } },
    //                                          { 3, coord_t{ 12, 20 } } };
    std::map<size_t, coord_t> aligned = { { 1, coord_t{ 47, 30 } },
                                          { 2, coord_t{ 29, 59 } },
                                          { 3, coord_t{ 56, 35 } } };
    std::map<size_t, coord_t> unaligned;
    map_t aligned_map = {};
    for (auto&& light : map)
    {
        if (light.second == 1)
        {
            unaligned[1] = light.first;
        }
        if (light.second == 2)
        {
            unaligned[2] = light.first;
        }
        if (light.second == 3)
        {
            unaligned[3] = light.first;
        }
        if (light.second == 2026)
        {
            unaligned[2026] = light.first;
        }
    }
    /**
     * matrix transformations:
     * _______    _____   _____   ______
     * | A, C | . | x | + | E | = | x' |
     * | B, D |   | y |   | F |   | y' |
     * |______|   |___|   |___|   |____|
     *
     * Ax + By + E = x'
     * Cx + Dy + F = y'
     *
     * =====================
     * A(u[1].x) + B(u[1].y) + E = a[1].x
     * C(u[1].x) + D(u[1].y) + F = a[1].y
     *
     * A(u[2].x) + B(u[2].y) + E = a[2].x
     * C(u[2].x) + D(u[2].y) + F = a[2].y
     *
     * A(u[3].x) + B(u[3].y) + E = a[3].x
     * C(u[3].x) + D(u[3].y) + F = a[3].y
     *
     * =====================
     * UD(3-1) = u[3] - u[1]
     * UD(2-1) = u[2] - u[1]
     *
     * DN = UD(3-1).x*UD(2-1).y - UD(2-1).x*UD(3-1).y
     *
     * AD(3-1) = a[3] - a[1]
     * AD(2-1) = a[2] - a[1]
     *
     * A = ( AD(3-1).x*UD(2-1).y - AD(2-1).x*UD(3-1).y ) / DN
     * B = ( UD(3-1).x*AD(2-1).x - UD(2-1).x*AD(3-1).x ) / DN
     * C = ( AD(3-1).y*UD(2-1).y - AD(2-1).y*UD(3-1).y ) / DN
     * D = ( UD(3-1).x*AD(2-1).y - UD(2-1).x*AD(3-1).y ) / DN
     *
     * E = a[1].x - A(u[1].x) - B(u[1].y)
     * F = a[1].y - C(u[1].x) - D(u[1].y)
     *
     * a[2026] = { A(u[2026].x) + B(u[2026].y) + E, C(u[2026].x) + D(u[2026].y) + F }
     */
    auto u1   = unaligned[1];
    auto u2   = unaligned[2];
    auto u3   = unaligned[3];
    auto ud31 = u3 - u1;
    auto ud21 = u2 - u1;
    auto DN   = ud31.x * ud21.y - ud21.x * ud31.y;

    auto a1   = aligned[1];
    auto a2   = aligned[2];
    auto a3   = aligned[3];
    auto ad31 = a3 - a1;
    auto ad21 = a2 - a1;

    auto A = (ad31.x * ud21.y - ad21.x * ud31.y) / DN;
    auto B = (ud31.x * ad21.x - ud21.x * ad31.x) / DN;
    auto C = (ad31.y * ud21.y - ad21.y * ud31.y) / DN;
    auto D = (ud31.x * ad21.y - ud21.x * ad31.y) / DN;

    auto E = a1.x - A * u1.x - B * u1.y;
    auto F = a1.y - C * u1.x - D * u1.y;

    auto u2026    = unaligned[2026];
    coord_t a2026 = { A * u2026.x + B * u2026.y + E, C * u2026.x + D * u2026.y + F };
    std::cout << "2026 be at: " << a2026 << std::endl;
    return result;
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
