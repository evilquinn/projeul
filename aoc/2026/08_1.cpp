
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <cmath>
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
        /**
         * As read_idx grows by one, write_idx (buf.size()) grows by read_idx.
         *
         * Let's say write_idx ~= SUM_TO(max_read_idx);
         *
         * So, when writing at some SUM_TO(x) index, we only need to be able to read from index x.
         *
         * Let max_write_idx = begin_offset + begin + size
         * Let max_write_idx = SUM_TO(x);
         *
         * max_write_idx = (x(x+1))/2
         *
         * x = ((-1 + sqrt(1 + 8*max_write_idx))/2) + 1
         *
         * BUT, we might need to see beyond x in order to reach it when walking backward copying...
         * so buf needs to hold at least x + read_size, where read_size will be x + 1, so
         *
         * max_read_idx = 2 * x + 1;
         *
         */
        const size_t block_size     = 1024;
        const size_t begin_offset   = 100000000000000;
        const size_t max_write_idx  = begin_offset + begin + size + block_size;
        const size_t x              = (sqrt(1 + 8 * max_write_idx) - 1) / 2 + 1;
        const size_t max_read_idx   = 2 * x + 1;
        const size_t password_begin = begin_offset + begin - 1;
        size_t offset               = 0;
        std::vector<char> buf(seed.begin(), seed.end());
        buf.reserve(max_read_idx);
        size_t write_offset = buf.size();
        std::vector<char> write_buf;
        write_buf.reserve(size);
        size_t read_idx = 0;
        while (true)
        {
            size_t read_size        = offset + read_idx + 1;
            size_t reverse_read_idx = read_idx + (read_size - 1);
            if (buf.size() < max_read_idx)
            {
                // we only need to keep writing to buf until we reach max_read_idx
                for (size_t count = 0; count < read_size; ++count)
                {
                    buf.push_back(buf[reverse_read_idx - count]);
                }
            }
            if (write_offset + read_size >= password_begin)
            {
                // we only need to write to write_buf once a given read contains part of the password
                auto diff = password_begin - write_offset;
                read_size -= diff;
                reverse_read_idx -= diff;
                write_offset += diff;
                for (size_t count = 0; count < read_size; ++count)
                {
                    write_buf.push_back(buf[reverse_read_idx - count]);
                    if (write_buf.size() >= size)
                    {
                        // once we got all of the password, return
                        return std::string{ write_buf.data(), size };
                    }
                }
            }
            else
            {
                write_offset += read_size;
            }
            ++read_idx;
        }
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
    auto test_result = read_cracker(test_input).crack();
    std::cout << "test_result: " << test_result << std::endl;

    auto result = read_cracker(input).crack();
    std::cout << "result: " << result << std::endl;
    return 0;
}
