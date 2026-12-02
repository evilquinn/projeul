
#include <algorithm>
#include <aoc/path_def.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string test_string = "roygbvroygbv";
std::vector<char> test_data{ test_string.begin(), test_string.end() };

std::vector<std::pair<std::string, size_t>> test_programs = { { "obbvb", 16 },
                                                              { "roygbv", 11 },
                                                              { "vbgyor", 30 },
                                                              { "vvvvvv", 35 } };

size_t apply_program(const std::vector<char>& waypoints, const std::string& program)
{
    size_t result = 0;
    auto pos      = waypoints.begin();
    for (auto colour_next : program)
    {
        if (pos == waypoints.end())
        {
            break;
        }
        auto pos_next = std::find(std::next(pos), waypoints.end(), colour_next);
        auto dist     = std::distance(pos, pos_next);
        result += dist;
        pos = std::find(waypoints.begin(), waypoints.end(), colour_next);
    }
    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/02_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    for (auto&& program : test_programs)
    {
        auto result = apply_program(test_data, program.first);
        std::cout << "program: " << program.first << ", expected: " << program.second << ", result: " << result
                  << std::endl;
    }

    std::string line;
    std::getline(input, line);
    auto result = apply_program(test_data, line);
    std::cout << "result: " << result << std::endl;

    return 0;
}
