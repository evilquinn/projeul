
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string test_string =
    "rgbrgbrgbr\n"
    "?rv\n"
    "o??v???y\n"
    "??bg?v??\n"
    "??b?????\n"
    "???\n";

std::string test_string2 =
    "rro??\n"
    "?g\n"
    "?g???\n"
    "??r?????\n"
    "??g?\n"
    "??\n"
    "yy?v?o\n"
    "???v\n"
    "b?g??\n"
    "?y??v?or\n"
    "????r?o\n"
    "??\n"
    "?????\n"
    "?r??v?r\n";

bool test_pattern(const std::string& barcode, std::string pattern)
{
    size_t barcode_pos = 0;
    size_t pattern_pos = 0;
    while (barcode_pos < barcode.size())
    {
        const auto barcode_char = barcode.at(barcode_pos);
        auto& pattern_char      = pattern[pattern_pos];
        if (barcode_char != pattern_char)
        {
            if (pattern_char == '?')
            {
                pattern_char = barcode_char;
            }
            else if (barcode_char != '?')
            {
                return false;
            }
        }
        ++barcode_pos;
        ++pattern_pos %= pattern.size();
    }
    return true;
}

size_t num_instructions(const std::string& barcode)
{
    for (size_t pattern_length = 1; pattern_length <= barcode.size(); ++pattern_length)
    {
        std::string pattern{ barcode.data(), pattern_length };
        if (test_pattern(barcode, pattern))
        {
            return pattern_length;
        }
    }
    return 0;
}

size_t instruction_sum(std::istream& input)
{
    auto result = 0;
    std::string line;
    while (std::getline(input, line))
    {
        result += num_instructions(line);
    }
    return result;
}

std::string concat_input(std::istream& input)
{
    std::string catd;
    std::string line;
    while (std::getline(input, line))
    {
        catd += line;
    }
    return catd;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/04_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    std::stringstream test_input(test_string);
    auto test_result = instruction_sum(test_input);
    std::cout << "test_result: " << test_result << std::endl;

    // auto result = instruction_sum(input);
    // std::cout << "result: " << result << std::endl;

    std::stringstream test_input2(test_string2);
    auto test_result2 = num_instructions(concat_input(test_input2));
    std::cout << "test_result2: " << test_result2 << std::endl;

    auto result2 = num_instructions(concat_input(input));
    std::cout << "result2: " << result2 << std::endl;

    return 0;
}
