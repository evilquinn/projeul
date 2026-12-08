
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <optional>
#include <queue>
#include <regex>
#include <set>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string test_string =
    "Seed: abcde\n"
    "Password start: 60\n"
    "Password length: 8\n";

struct cracker
{
    cracker() = default;
    cracker(const std::string& seed, size_t begin, size_t size) : seed(seed), begin(begin), size(size) {}
    std::string seed;
    size_t begin;
    size_t size;

    std::string crack()
    {
        size_t buf_reserve = 2 * (begin + size);
        std::vector<char> buf(seed.begin(), seed.end());
        buf.reserve(buf_reserve);
        size_t read_idx = 0;
        while (buf.size() < begin + size)
        {
            size_t read_size        = read_idx + 1;
            size_t reverse_read_idx = read_idx + (read_size - 1);
            for (size_t count = 0; count < read_size; ++count, --reverse_read_idx)
            {
                buf.push_back(buf[reverse_read_idx]);
                if (buf.size() >= begin + size)
                {
                    return std::string{ buf.data() + begin - 1, size };
                }
            }
            ++read_idx;
        }
        return std::string{};
    }
};

cracker read_cracker(std::istream& input)
{
    std::string line;
    std::getline(input, line);
    std::string seed(std::next(std::find(line.begin(), line.end(), ' ')), line.end());
    std::getline(input, line);
    size_t begin = 0;
    sscanf(line.data(), "Password start: %lu", &begin);
    std::getline(input, line);
    size_t size = 0;
    sscanf(line.data(), "Password length: %lu", &size);
    return cracker{ seed, begin, size };
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/08_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    std::stringstream test_input(test_string);
    auto test_result = read_cracker(test_input);
    std::cout << "test_result: " << test_result.crack() << std::endl;

    auto result = read_cracker(input);
    std::cout << "result: " << result.crack() << std::endl;
    return 0;
}
