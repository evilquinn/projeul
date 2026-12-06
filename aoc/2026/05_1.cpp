
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <boost/lexical_cast.hpp>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::function<std::string(const std::string&)> make_appender(const std::string& button_value)
{
    return [button_value](const std::string& display) -> std::string {
        if (display.size() == 4)
        {
            return display;
        }
        auto updated = display;
        if (updated == "0")
        {
            updated = "";
        }
        return updated.append(button_value);
    };
}

std::function<std::string(const std::string&)> make_multiplier(int button_value)
{
    return [button_value](const std::string& display) -> std::string {
        auto display_value = boost::lexical_cast<int>(display);
        display_value *= button_value;
        auto updated = boost::lexical_cast<std::string>(display_value);
        if (updated.size() > 4)
        {
            return display;
        }
        return updated;
    };
}

std::function<std::string(const std::string&)> make_divider(int button_value)
{
    return [button_value](const std::string& display) -> std::string {
        auto value = boost::lexical_cast<int>(display);
        value /= button_value;
        return boost::lexical_cast<std::string>(value);
    };
}

std::function<std::string(const std::string&)> make_replacer(char replace, char replace_with)
{
    return [replace, replace_with](const std::string& display) -> std::string {
        auto updated = display;
        for (auto&& c : updated)
        {
            if (c == replace)
            {
                c = replace_with;
            }
        }
        return updated;
    };
}

std::function<std::string(const std::string&)> make_oct()
{
    return [](const std::string& display) -> std::string {
        auto value                       = boost::lexical_cast<int>(display);
        char oct_buf[display.size() + 2] = { 0 };
        snprintf(oct_buf, display.size() + 2, "%o", value);
        if (strlen(oct_buf) > 4)
        {
            return display;
        }
        return std::string(oct_buf);
    };
}

std::function<std::string(const std::string&)> make_bksp()
{
    return [](const std::string& display) -> std::string {
        auto updated = display;
        if (updated.size() > 1)
        {
            updated.pop_back();
        }
        else
        {
            updated = "0";
        }
        return updated;
    };
}

std::vector<std::function<std::string(const std::string&)>> make_test_instructions()
{
    // [9] [*9] [/2] [1->9] [oct] [bksp]
    std::vector<std::function<std::string(const std::string&)>> instructions;
    instructions.push_back(make_appender("9"));
    instructions.push_back(make_multiplier(9));
    instructions.push_back(make_divider(2));
    instructions.push_back(make_replacer('1', '9'));
    instructions.push_back(make_oct());
    instructions.push_back(make_bksp());
    return instructions;
}

std::vector<std::function<std::string(const std::string&)>> make_instructions()
{
    // [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]
    std::vector<std::function<std::string(const std::string&)>> instructions;
    instructions.push_back(make_multiplier(7));
    instructions.push_back(make_multiplier(8));
    instructions.push_back(make_bksp());
    instructions.push_back(make_replacer('0', '1'));
    instructions.push_back(make_replacer('1', '9'));
    instructions.push_back(make_oct());
    instructions.push_back(make_appender("8"));
    instructions.push_back(make_divider(2));
    instructions.push_back(make_appender("9"));
    return instructions;
}

auto instructions = make_instructions();

size_t do_the_thing()
{
    std::unordered_set<std::string> display_cache;
    std::queue<std::string> displays;
    displays.emplace(std::string("0"));
    while (displays.size() > 0)
    {
        auto current = displays.front();
        displays.pop();
        for (size_t i = 0; i < instructions.size(); ++i)
        {
            auto next_display = instructions[i](current);
            if (next_display != current && display_cache.count(next_display) == 0)
            {
                displays.emplace(next_display);
                display_cache.insert(next_display);
            }
        }
    }

    // magic above
    size_t result = 0;
    for (auto&& display : display_cache)
    {
        auto value = boost::lexical_cast<size_t>(display);
        result += value;
    }
    return result;
}

int main()
{
    auto result = do_the_thing();
    std::cout << "result: " << result << std::endl;

    return 0;
}
