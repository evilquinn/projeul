
#include <algorithm>
#include <aoc/coord.hpp>
#include <aoc/path_def.hpp>
#include <boost/lexical_cast.hpp>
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
    "A is at 10606,13707\n"
    "B is +17,-161 from A\n"
    "C is -91,+60 from D\n"
    "E is at 10379,13888\n"
    "G is +0,-0 from H\n"
    "SHOVEL is between F and C\n"
    "F is at 9960,13817\n"
    "D is between E and B\n";
using coord_t                    = coord_util::basic_coord<int>;
using coord_to_subject_t         = std::map<coord_t, std::string>;
using subject_to_coord_t         = std::map<std::string, coord_t>;
using map_t                      = std::pair<coord_to_subject_t, subject_to_coord_t>;
std::vector<std::regex> patterns = { std::regex{ "([A-Z]+) is at ([-+]?\\d+),([-+]?\\d+)" },
                                     std::regex{ "([A-Z]+) is ([-+]?\\d+),([-+]?\\d+) from ([A-Z]+)" },
                                     std::regex{ "([A-Z]+) is between ([A-Z]+) and ([A-Z]+)" } };

struct is_atter
{
    is_atter(const std::string& subject, coord_t pos) : subject(subject), pos(pos) {}
    bool operator()(map_t& map)
    {
        map.first[pos]      = subject;
        map.second[subject] = pos;
        return true;
    }
    std::string subject;
    coord_t pos;
};
struct is_fromer
{
    is_fromer(const std::string& subject, coord_t dist, const std::string& object)
        : subject(subject), dist(dist), object(object)
    {
    }
    bool operator()(map_t& map)
    {
        if (map.second.count(object) == 0)
        {
            return false;
        }
        auto object_pos        = map.second[object];
        auto subject_pos       = object_pos + dist;
        map.first[subject_pos] = subject;
        map.second[subject]    = subject_pos;
        return true;
    }
    std::string subject;
    coord_t dist;
    std::string object;
};
struct is_betweener
{
    is_betweener(const std::string& subject, const std::string& lhs, const std::string& rhs)
        : subject(subject), lhs(lhs), rhs(rhs)
    {
    }
    bool operator()(map_t& map)
    {
        if (map.second.count(lhs) == 0 || map.second.count(rhs) == 0)
        {
            return false;
        }
        // lhs <--dist/2--> subject <--dist/2--> rhs
        auto lhs_pos = map.second[lhs];
        auto rhs_pos = map.second[rhs];
        auto dist    = rhs_pos - lhs_pos;
        dist.x /= 2;
        dist.y /= 2;
        auto subject_pos       = lhs_pos + dist;
        map.first[subject_pos] = subject;
        map.second[subject]    = subject_pos;
        return true;
    }
    std::string subject;
    std::string lhs;
    std::string rhs;
};

struct is_left_of
{
    is_left_of(const std::string& subject, const std::string& rhs, const std::string& rrhs)
        : subject(subject), rhs(rhs), rrhs(rrhs)
    {
    }
    bool operator()(map_t& map)
    {
        if (map.second.count(rhs) == 0 || map.second.count(rrhs) == 0)
        {
            return false;
        }
        // subject <--dist--> rhs <--dist--> rrhs
        auto rhs_pos           = map.second[rhs];
        auto rrhs_pos          = map.second[rrhs];
        auto dist              = rrhs_pos - rhs_pos;
        auto subject_pos       = rhs_pos - dist;
        map.first[subject_pos] = subject;
        map.second[subject]    = subject_pos;
        return true;
    }
    std::string subject;
    std::string rhs;
    std::string rrhs;
};
struct is_right_of
{
    is_right_of(const std::string& subject, const std::string& lhs, const std::string& llhs)
        : subject(subject), lhs(lhs), llhs(llhs)
    {
    }
    bool operator()(map_t& map)
    {
        if (map.second.count(lhs) == 0 || map.second.count(llhs) == 0)
        {
            return false;
        }
        // llhs <--dist--> lhs <--dist--> subject
        auto lhs_pos           = map.second[lhs];
        auto llhs_pos          = map.second[llhs];
        auto dist              = lhs_pos - llhs_pos;
        auto subject_pos       = lhs_pos + dist;
        map.first[subject_pos] = subject;
        map.second[subject]    = subject_pos;
        return true;
    }
    std::string subject;
    std::string lhs;
    std::string llhs;
};

map_t read_notes(std::istream& is)
{
    map_t result;
    std::string line;
    std::multimap<std::string, std::function<bool(map_t&)>> ops;
    while (std::getline(is, line))
    {
        std::smatch matches;
        if (std::regex_match(line, matches, patterns[0]))
        {
            auto subject = matches[1].str();
            coord_t pos{ boost::lexical_cast<int>(matches[2].str()), boost::lexical_cast<int>(matches[3].str()) };
            ops.emplace(std::make_pair(subject, is_atter{ subject, pos }));
        }
        else if (std::regex_match(line, matches, patterns[1]))
        {
            auto subject = matches[1].str();
            coord_t dist{ boost::lexical_cast<int>(matches[2].str()), boost::lexical_cast<int>(matches[3].str()) };
            auto object = matches[4].str();
            ops.emplace(std::make_pair(subject, is_fromer{ subject, dist, object }));
            ops.emplace(std::make_pair(object, is_fromer{ object, coord_t{ dist.x * -1, dist.y * -1 }, subject }));
        }
        else if (std::regex_match(line, matches, patterns[2]))
        {
            auto subject = matches[1].str();
            auto lhs     = matches[2].str();
            auto rhs     = matches[3].str();
            ops.emplace(std::make_pair(subject, is_betweener{ subject, lhs, rhs }));
            ops.emplace(std::make_pair(lhs, is_left_of{ lhs, subject, rhs }));
            ops.emplace(std::make_pair(rhs, is_right_of{ rhs, subject, lhs }));
        }
    }

    auto curr = ops.begin();
    while (ops.size() > 0)
    {
        if (result.second.count(curr->first) > 0)
        {
            ++curr;
            if (curr == ops.end())
            {
                curr = ops.begin();
            }
            continue;
        }
        auto curr_ops = ops.equal_range(curr->first);
        bool applied  = false;
        for (auto curr_op = curr_ops.first; curr_op != curr_ops.second; ++curr_op)
        {
            if (curr_op->second(result))
            {
                applied = true;
                if (curr->first == "SHOVEL")
                {
                    auto target_pos = result.second["SHOVEL"];
                    throw std::runtime_error(boost::lexical_cast<std::string>(target_pos.x) + "," +
                                             boost::lexical_cast<std::string>(target_pos.y));
                }
                curr = ops.erase(curr_ops.first, curr_ops.second);
                if (curr == ops.end())
                {
                    curr = ops.begin();
                }
                break;
            }
        }
        if (!applied)
        {
            curr = curr_ops.second;
            if (curr == ops.end())
            {
                curr = ops.begin();
            }
        }
    }
    return result;
}

int main()
{
    std::string input_path(PROJEUL_AOC_PATH "/07_input.txt");
    std::ifstream input(input_path);
    if (!input)
    {
        throw std::runtime_error(std::string("Error reading input file: ").append(input_path));
    }

    // std::stringstream test_input(test_string);
    auto result = read_notes(input);
    std::cout << "result: " << result.second["SHOVEL"] << std::endl;
    return 0;
}
