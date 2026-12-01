
#include <algorithm>
#include <aoc/path_def.hpp>
#include <cmath>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::string test_string =
"0:\n"
"###\n"
"##.\n"
"##.\n"
"\n"
"1:\n"
"###\n"
"##.\n"
".##\n"
"\n"
"2:\n"
".##\n"
"###\n"
"##.\n"
"\n"
"3:\n"
"##.\n"
"###\n"
"##.\n"
"\n"
"4:\n"
"###\n"
"#..\n"
"###\n"
"\n"
"5:\n"
"###\n"
".#.\n"
"###\n"
"\n"
"4x4: 0 0 0 0 2 0\n"
"12x5: 1 0 1 0 2 2\n"
"12x5: 1 0 1 0 3 2\n";



int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/12_input.txt");
    std::ifstream ifs(input_path);
    if (!ifs)
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));

    std::istringstream iss(test_string);

    std::cout << "hello" << std::endl;

    return 0;
}
