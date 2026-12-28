#include "api/bilibili/result/dynamic_video.h"

int main() {
    const auto input = nlohmann::json::parse(R"({"items":[
        {"mid":"123", "uname":"A"},
        {"mid":456, "has_update":true},
        {"mid":"bad"},
        {"mid":789, "face":"avatar"}
    ]})");
    const auto result = input.get<bilibili::DynamicUpListResultWrapper>();
    if (result.items.size() != 3) return 1;
    if (result.items[0].mid != 123 || result.items[0].uname != "A") return 2;
    if (result.items[1].mid != 456 || !result.items[1].has_update) return 3;
    if (result.items[2].mid != 789 || result.items[2].face != "avatar") return 4;
    return 0;
}
