#define BOOST_TEST_MODULE test_ip_filter

#include <boost/test/unit_test.hpp>
#include <algorithm>
#include <array>
#include <string>
#include <vector>

using IpAddress = std::array<unsigned char, 4>;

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
    IpAddress ip{};
    for (std::size_t i = 0; i < 4; ++i)
        ip[i] = static_cast<unsigned char>(std::stoi(parts.at(i)));
    return ip;
}

BOOST_AUTO_TEST_SUITE(test_ip_filter)

BOOST_AUTO_TEST_CASE(test_split)
{
    auto parts = split("1.2.3.4", '.');
    BOOST_CHECK_EQUAL(parts.size(), 4);
    BOOST_CHECK_EQUAL(parts[0], "1");
    BOOST_CHECK_EQUAL(parts[1], "2");
    BOOST_CHECK_EQUAL(parts[2], "3");
    BOOST_CHECK_EQUAL(parts[3], "4");
}

BOOST_AUTO_TEST_CASE(test_parse_ip)
{
    auto ip = parse_ip("46.70.1.2");
    BOOST_CHECK_EQUAL(static_cast<int>(ip[0]), 46);
    BOOST_CHECK_EQUAL(static_cast<int>(ip[1]), 70);
    BOOST_CHECK_EQUAL(static_cast<int>(ip[2]), 1);
    BOOST_CHECK_EQUAL(static_cast<int>(ip[3]), 2);
}

BOOST_AUTO_TEST_CASE(test_lexicographic_sort)
{
    std::vector<IpAddress> ips = {
        parse_ip("1.1.1.1"),
        parse_ip("1.10.1.1"),
        parse_ip("1.2.1.1")
    };

    std::sort(ips.begin(), ips.end());

    BOOST_CHECK_EQUAL(static_cast<int>(ips[0][1]), 1);
    BOOST_CHECK_EQUAL(static_cast<int>(ips[1][1]), 2);
    BOOST_CHECK_EQUAL(static_cast<int>(ips[2][1]), 10);
}

BOOST_AUTO_TEST_CASE(test_filter_first_byte_46_70)
{
    std::vector<IpAddress> ips = {
        parse_ip("46.70.1.1"),
        parse_ip("46.70.2.2"),
        parse_ip("46.71.1.1"),
        parse_ip("47.70.1.1")
    };

    std::vector<IpAddress> filtered;
    for (const auto& ip : ips)
        if (ip[0] == 46 && ip[1] == 70)
            filtered.push_back(ip);

    BOOST_CHECK_EQUAL(filtered.size(), 2);
}

BOOST_AUTO_TEST_SUITE_END()