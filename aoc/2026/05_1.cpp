
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <boost/lexical_cast.hpp>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::vector<std::function<std::string(std::string)>> make_test_instructions()
{
    std::vector<std::function<std::string(std::string)>> instructions;
    instructions.push_back([](std::string display) -> std::string {
        if (display == "0")
        {
            display = "";
        }
        return display.append("9");
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value *= 9;
        return display = boost::lexical_cast<std::string>(value);
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value /= 2;
        return display = boost::lexical_cast<std::string>(value);
    });
    instructions.push_back([](std::string display) -> std::string {
        for (auto&& c : display)
        {
            if (c == '1')
            {
                c = '9';
            }
        }
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value                       = boost::lexical_cast<int>(display);
        char oct_buf[display.size() + 2] = { 0 };
        snprintf(oct_buf, display.size() + 2, "%o", value);
        display.assign(oct_buf);
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        if (display.size() > 1)
        {
            display.pop_back();
        }
        else
        {
            display = "0";
        }
        return display;
    });
    return instructions;
}

std::vector<std::function<std::string(std::string)>> make_instructions()
{
    // [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]
    std::vector<std::function<std::string(std::string)>> instructions;
    instructions.push_back([](std::string display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value *= 7;
        return display = boost::lexical_cast<std::string>(value);
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value *= 8;
        return display = boost::lexical_cast<std::string>(value);
    });
    instructions.push_back([](std::string display) -> std::string {
        if (display.size() > 1)
        {
            display.pop_back();
        }
        else
        {
            display = "0";
        }
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        for (auto&& c : display)
        {
            if (c == '0')
            {
                c = '1';
            }
        }
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        for (auto&& c : display)
        {
            if (c == '1')
            {
                c = '9';
            }
        }
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value                       = boost::lexical_cast<int>(display);
        char oct_buf[display.size() + 2] = { 0 };
        snprintf(oct_buf, display.size() + 2, "%o", value);
        display.assign(oct_buf);
        return display;
    });
    instructions.push_back([](std::string display) -> std::string {
        if (display == "0")
        {
            display = "";
        }
        return display.append("8");
    });
    instructions.push_back([](std::string display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value /= 2;
        return display = boost::lexical_cast<std::string>(value);
    });
    instructions.push_back([](std::string display) -> std::string {
        if (display == "0")
        {
            display = "";
        }
        return display.append("9");
    });
    return instructions;
}

auto instructions = make_instructions();

size_t do_the_thing()
{
    std::unordered_set<std::string> displays;
    std::string display = "0";
    for (size_t i = 0; i < instructions.size(); ++i)
    {
        auto i_display = instructions[i](display);
        displays.insert(i_display);
        for (size_t j = 0; j < instructions.size(); ++j)
        {
            auto j_display = instructions[j](i_display);
            displays.insert(j_display);
            for (size_t k = 0; k < instructions.size(); ++k)
            {
                auto k_display = instructions[k](j_display);
                displays.insert(k_display);
            }
        }
    }
    size_t result = 0;
    for (auto&& display : displays)
    {
        auto value = boost::lexical_cast<size_t>(display);
        result += value;
    }
    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/04_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    auto result = do_the_thing();
    std::cout << "result: " << result << std::endl;

    return 0;
}
