//
// Created by fang on 2022/8/18.
//

#pragma once

#include "bilibili/util/json.hpp"
#include <stdexcept>
#include "user_result.h"
#include "home_result.h"
#include "dynamic_article.h"

namespace bilibili {

class DynamicVideoResult {
public:
    uint64_t aid = 0;
    std::string bvid;
    std::string pic;
    std::string title;
    int duration = 0;
    int pubdate  = 0;
    UserSimpleResult owner;
    VideoSimpleStateResult stat;
};
inline void to_json(nlohmann::json& nlohmann_json_j, const DynamicVideoResult& nlohmann_json_t) {
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, aid, bvid, pic, title, duration, pubdate, stat));
}
inline void from_json(const nlohmann::json& nlohmann_json_j, DynamicVideoResult& nlohmann_json_t) {
    if (nlohmann_json_j.contains("owner")) {
        nlohmann_json_j.at("owner").get_to(nlohmann_json_t.owner);
    } else if (nlohmann_json_j.contains("author")) {
        nlohmann_json_j.at("author").get_to(nlohmann_json_t.owner);
    }
    if (nlohmann_json_j.at("duration").is_number()) {
        nlohmann_json_j.at("duration").get_to(nlohmann_json_t.duration);
    }
    if (nlohmann_json_j.at("pubdate").is_number()) {
        nlohmann_json_j.at("pubdate").get_to(nlohmann_json_t.pubdate);
    }
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_FROM, aid, bvid, pic, title, stat));
}

typedef std::vector<DynamicVideoResult> DynamicVideoListResult;
typedef std::vector<DynamicArticleResult> DynamicArticleListResult;

template <typename Item>
class DynamicListResultWrapper {
public:
    Item items;
    bool has_more{};
    std::string offset;
    std::string update_baseline;
    unsigned int update_num{};
    unsigned int page{};
};
template <typename Item>
inline void from_json(const nlohmann::json& nlohmann_json_j, DynamicListResultWrapper<Item>& nlohmann_json_t) {
    if (nlohmann_json_j.contains("items") && nlohmann_json_j.at("items").is_array()) {
        nlohmann_json_j.at("items").get_to(nlohmann_json_t.items);
    }
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_FROM, has_more, offset, update_baseline, update_num));
}

class DynamicUpResult {
public:
    bool has_update{};
    std::string face;
    std::string uname;
    uint64_t mid{};
};
inline void from_json(const nlohmann::json& value, DynamicUpResult& result) {
    result.has_update = value.value("has_update", false);
    result.face = value.value("face", std::string{});
    result.uname = value.value("uname", std::string{});
    const auto& mid = value.at("mid");
    if (mid.is_string()) {
        const auto text = mid.get<std::string>();
        size_t end = 0;
        result.mid = std::stoull(text, &end);
        if (end != text.size()) throw std::invalid_argument("invalid dynamic UP mid");
    } else if (mid.is_number_unsigned() || (mid.is_number_integer() && mid.get<int64_t>() >= 0)) {
        result.mid = mid.get<uint64_t>();
    } else {
        throw std::invalid_argument("invalid dynamic UP mid type");
    }
    if (result.mid == 0) throw std::invalid_argument("empty dynamic UP mid");
}

typedef std::vector<DynamicUpResult> DynamicUpListResult;

class DynamicUpListResultWrapper {
public:
    DynamicUpListResult items;
};
inline void from_json(const nlohmann::json& nlohmann_json_j, DynamicUpListResultWrapper& nlohmann_json_t) {
    if (nlohmann_json_j.contains("items") && nlohmann_json_j.at("items").is_array()) {
        for (const auto& item : nlohmann_json_j.at("items")) {
            try {
                nlohmann_json_t.items.push_back(item.get<DynamicUpResult>());
            } catch (const std::exception&) {
                // One malformed account must not hide the rest of the followed UP list.
            }
        }
    }
}
};  // namespace bilibili
