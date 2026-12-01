
#include <algorithm>
#include <aoc/path_def.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string test_data =
    "57\n"
    "57\n"
    "55\n"
    "57\n"
    "76\n"
    "78\n"
    "57\n"
    "45\n"
    "43\n"
    "78\n"
    "43\n"
    "76\n"
    "43\n"
    "78\n"
    "57\n"
    "45\n"
    "57\n"
    "76\n"
    "43\n"
    "43\n"
    "76\n";

using id_count_map_type = std::unordered_map<size_t, size_t>;

size_t multiply_most_frequent_ids(std::istream& is, size_t top_n)
{
    id_count_map_type cache;
    std::string line;
    while (std::getline(is, line))
    {
        if (line.size() == 0)
        {
            continue;
        }
        int id;
        sscanf(line.c_str(), "%d", &id);
        cache[id] += 1;
    }
    if (cache.size() < top_n)
    {
        throw std::runtime_error("cache less than top_n");
    }
    std::vector<std::pair<size_t, size_t>> sorted_cache{ cache.begin(), cache.end() };
    std::partial_sort(sorted_cache.begin(),
                      sorted_cache.begin() + top_n,
                      sorted_cache.end(),
                      [](const std::pair<size_t, size_t>& lhs, const std::pair<size_t, size_t>& rhs) {
                          // sort ascending (part 2) order by count
                          return lhs.second < rhs.second;
                      });
    size_t result = 1;
    for (auto it = sorted_cache.begin(); it != sorted_cache.begin() + top_n; ++it)
    {
        result *= it->first;
    }
    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/01_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    std::stringstream test_input(test_data);
    auto result = multiply_most_frequent_ids(input, 3);

    std::cout << "result: " << result << std::endl;

    return 0;
}
