
#include <algorithm>
#include <aoc/path_def.hpp>
#include <boost/algorithm/string.hpp>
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
    "aaa: you hhh\n"
    "you: bbb ccc\n"
    "bbb: ddd eee\n"
    "ccc: ddd eee fff\n"
    "ddd: ggg\n"
    "eee: out\n"
    "fff: out\n"
    "ggg: out\n"
    "hhh: ccc fff iii\n"
    "iii: out\n";

using connections_t = std::unordered_set<std::string>;
using devices_t     = std::map<std::string, connections_t>;

devices_t read_devices(std::istream& is)
{
    devices_t devices;
    std::string line;
    while (std::getline(is, line))
    {
        auto dev_begin = line.begin();
        auto dev_end   = std::find(dev_begin, line.end(), ':');
        std::string dev(dev_begin, dev_end);
        auto conns_begin = std::find_if_not(dev_end, line.end(), boost::is_any_of(": "));
        auto conns_delim = std::find(conns_begin, line.end(), ' ');
        while (conns_begin != line.end())
        {
            std::string conn(conns_begin, conns_delim);
            devices[dev].insert(conn);
            conns_begin = conns_delim == line.end() ? line.end() : std::next(conns_delim);
            conns_delim = std::find(conns_begin, line.end(), ' ');
        }
    }
    return devices;
}

devices_t reverse_devices(const devices_t& devices)
{
    devices_t reversed;
    for (auto&& [device, connections] : devices)
    {
        for (auto connection : connections)
        {
            reversed[connection].insert(device);
        }
    }
    return reversed;
}

size_t count_paths(const devices_t& devices, const std::string& start, const std::string& destination)
{
    using path_t = std::pair<std::string, std::unordered_set<std::string>>;
    std::queue<path_t> explore;
    explore.push({ start, { start } });
    size_t count = 0;
    while (explore.size() > 0)
    {
        auto path = std::move(explore.front());
        explore.pop();
        auto& [pos, locs] = path;
        if (devices.contains(pos))
        {
            for (auto&& next : devices.at(pos))
            {
                if (next == destination)
                {
                    ++count;
                }
                else if (!locs.contains(next))
                {
                    auto loc_locs = locs;
                    loc_locs.insert(next);
                    explore.push({ next, std::move(loc_locs) });
                }
            }
        }
    }
    return count;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/11_input.txt");
    std::ifstream ifs(input_path);
    if (!ifs)
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));

    std::istringstream iss(test_string);

    auto devices  = read_devices(ifs);
    auto reversed = reverse_devices(devices);
    auto result   = count_paths(devices, "you", "out");
    std::cout << "result: " << result << std::endl;

    std::cout << "hello" << std::endl;

    return 0;
}
