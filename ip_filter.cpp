#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

using IpAddress = std::array<unsigned char, 4>;
using IpRow = std::tuple<IpAddress, std::string, std::string>;

std::vector<std::string> split(const std::string& str, char d)
{
    std::vector<std::string> r;
    std::string::size_type start = 0;
    std::string::size_type stop = str.find_first_of(d);
    while (stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));
        start = stop + 1;
        stop = str.find_first_of(d, start);
    }
    r.push_back(str.substr(start));
    return r;
}

IpAddress parse_ip(const std::string& str)
{
    auto parts = split(str, '.');
    assert(parts.size() == 4);

    IpAddress ip{};
    for (std::size_t i = 0; i < 4; ++i)
    {
        auto value = std::stoi(parts.at(i));
        assert(value >= 0 && value <= 255);
        ip[i] = static_cast<unsigned char>(value);
    }
    return ip;
}

void print_ip(const IpAddress& ip)
{
    std::cout << static_cast<int>(ip[0]) << '.'
              << static_cast<int>(ip[1]) << '.'
              << static_cast<int>(ip[2]) << '.'
              << static_cast<int>(ip[3]) << std::endl;
}

int main(int argc, char const* argv[])
{
    try
    {
        std::vector<IpRow> ip_pool;

        for (std::string line; std::getline(std::cin, line);)
        {
            auto v = split(line, '\t');
            if (v.empty() || v.at(0).empty())
                continue;

            auto ip = parse_ip(v.at(0));
            auto text2 = v.size() > 1 ? v.at(1) : std::string{};
            auto text3 = v.size() > 2 ? v.at(2) : std::string{};

            ip_pool.emplace_back(ip, text2, text3);
        }

        std::sort(ip_pool.begin(), ip_pool.end(),
            [](const IpRow& lhs, const IpRow& rhs) {
                return std::get<0>(lhs) > std::get<0>(rhs);
            });

        for (const auto& row : ip_pool)
            print_ip(std::get<0>(row));

        for (const auto& row : ip_pool)
        {
            const auto& ip = std::get<0>(row);
            if (ip[0] == 1)
                print_ip(ip);
        }

        for (const auto& row : ip_pool)
        {
            const auto& ip = std::get<0>(row);
            if (ip[0] == 46 && ip[1] == 70)
                print_ip(ip);
        }

        for (const auto& row : ip_pool)
        {
            const auto& ip = std::get<0>(row);
            if (ip[0] == 46 || ip[1] == 46 || ip[2] == 46 || ip[3] == 46)
                print_ip(ip);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}