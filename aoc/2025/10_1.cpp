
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
#include <vector>

std::string test_string =
    "[.##.] (3) (1,3) (2) (2,3) (0,2) (0,1) {3,5,4,7}\n"
    "[...#.] (0,2,3,4) (2,3) (0,4) (0,1,2) (1,2,3,4) {7,5,12,7,2}\n"
    "[.###.#] (0,1,2,3,4) (0,3,4) (0,1,2,4,5) (1,2) {10,11,11,5,10,5}\n";

struct machine_t
{
    std::vector<bool> indicator_light;
    std::vector<std::vector<int>> button_wirings;
    std::vector<int> joltages;
};
using machines_t = std::vector<machine_t>;

std::vector<bool> push_button(std::vector<bool> lights, const std::vector<int>& button)
{
    for (auto&& val : button)
    {
        lights[val] = !lights[val];
    }
    return lights;
}

int fewest_presses(const machine_t& machine)
{
    std::map<std::vector<bool>, int> state;
    state[std::vector<bool>(machine.indicator_light.size(), false)] = 0;
    std::queue<std::pair<std::vector<bool>, int>> presses;
    presses.push(*state.begin());

    while (presses.size() > 0)
    {
        auto [curr, count] = presses.front();
        presses.pop();

        for (int i = 0; i < (int)machine.button_wirings.size(); ++i)
        {
            auto cand = push_button(curr, machine.button_wirings[i]);
            if (cand == machine.indicator_light)
            {
                return count + 1;
            }
            else
            {
                if (state[cand] == 0 || state[cand] > count + 1)
                {
                    state[cand] = count + 1;
                    presses.push(std::make_pair(cand, count+1));
                }
            }
        }
    }
    throw std::runtime_error("wtf?");
}

size_t sum_presses(const machines_t& machines){
    size_t result = 0;
    for(auto&& machine:machines){
        result += fewest_presses(machine);
    }
    return result;
}

machines_t read_machines(std::istream& is)
{
    machines_t machines;
    std::string line;
    while (std::getline(is, line))
    {
        machine_t machine;
        // indicator lights in square brackets
        auto sqbl = std::find(line.begin(), line.end(), '[');
        auto sqbr = std::find(sqbl, line.end(), ']');
        for (auto it = std::next(sqbl); it != sqbr; ++it)
        {
            if (*it == '.')
            {
                machine.indicator_light.push_back(false);
            }
            else
            {
                machine.indicator_light.push_back(true);
            }
        }

        // button wirings in round brackets
        auto brl      = std::find(line.begin(), line.end(), '{');
        auto rbl      = std::find(sqbr, brl, '(');
        auto next_rbl = rbl == brl ? brl : std::find(std::next(rbl), brl, '(');
        while (rbl != brl)
        {
            machine.button_wirings.push_back({});
            auto val_begin = std::next(rbl);
            auto delim     = std::find_if(rbl, brl, boost::is_any_of(",)"));
            while (delim != next_rbl)
            {
                int btn_val;
                std::string btn_str(val_begin, delim);
                sscanf(btn_str.c_str(), "%d", &btn_val);
                machine.button_wirings.back().push_back(btn_val);
                val_begin = std::next(delim);
                delim     = std::find_if(val_begin, next_rbl, boost::is_any_of(",)"));
            }
            rbl      = next_rbl;
            next_rbl = rbl == brl ? brl : std::find(std::next(rbl), brl, '(');
        }

        // joltages in braces
        auto delim     = std::find_if(brl, line.end(), boost::is_any_of(",}"));
        auto val_begin = std::next(brl);
        while (delim != line.end())
        {
            int joltage_val;
            std::string joltage_str(val_begin, delim);
            sscanf(joltage_str.c_str(), "%d", &joltage_val);
            machine.joltages.push_back(joltage_val);
            val_begin = std::next(delim);
            delim     = std::find_if(val_begin, line.end(), boost::is_any_of(",}"));
        }

        machines.push_back(machine);
    }

    return machines;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/10_input.txt");
    std::ifstream ifs(input_path);
    if (!ifs)
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));

    std::istringstream iss(test_string);

    auto machines = read_machines(ifs);
    auto result = sum_presses(machines);
    std::cout << "result: " << result << std::endl;


    std::cout << "hello" << std::endl;

    return 0;
}
