#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace wiliwili {

// PCDN / P2P nodes Bilibili sometimes hands out first: mcdn and szbdyd hosts,
// bare IP hosts, hosts with an explicit port, or an os=mcdn/pcdn query.
inline bool isPcdnUrl(std::string url) {
    std::transform(url.begin(), url.end(), url.begin(), [](unsigned char c) { return std::tolower(c); });
    size_t begin          = url.find("://");
    begin                 = begin == std::string::npos ? 0 : begin + 3;
    std::string authority = url.substr(begin, url.find_first_of("/?#", begin) - begin);
    if (authority.find(':') != std::string::npos) return true;
    if (authority.find_first_not_of("0123456789.") == std::string::npos) return true;
    if (authority.find(".mcdn.bilivideo.") != std::string::npos) return true;
    if (authority.find("szbdyd.com") != std::string::npos) return true;
    for (const char* os : {"os=mcdn", "os=pcdn"}) {
        for (const char* sep : {"?", "&"}) {
            size_t pos = url.find(std::string(sep) + os);
            if (pos == std::string::npos) continue;
            size_t after = pos + 1 + std::char_traits<char>::length(os);
            if (after == url.size() || url[after] == '&' || url[after] == '#') return true;
        }
    }
    return false;
}

// Moves PCDN URLs behind the others, keeping the original order within each group.
inline std::vector<std::string> preferStableCdn(std::vector<std::string> urls) {
    std::stable_partition(urls.begin(), urls.end(), [](const std::string& url) { return !isPcdnUrl(url); });
    return urls;
}

}  // namespace wiliwili
