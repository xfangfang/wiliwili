/**

██     ██ ██ ██      ██ ██     ██ ██ ██      ██
██     ██ ██ ██      ██ ██     ██ ██ ██      ██
██  █  ██ ██ ██      ██ ██  █  ██ ██ ██      ██
██ ███ ██ ██ ██      ██ ██ ███ ██ ██ ██      ██
 ███ ███  ██ ███████ ██  ███ ███  ██ ███████ ██

 Licensed under the GPL-3.0 license
*/

#include <borealis.hpp>
#include <utility>
#include <vector>

#include "utils/config_helper.hpp"
#include "utils/activity_helper.hpp"
#include "view/mpv_core.hpp"
#include "utils/switch_accounts.hpp"

#ifdef IOS
#include <SDL2/SDL_main.h>
#endif

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "-d") == 0) {
            brls::Logger::setLogLevel(brls::LogLevel::LOG_DEBUG);
        } else if (std::strcmp(argv[i], "-v") == 0) {
            brls::Application::enableDebuggingView(true);
        } else if (std::strcmp(argv[i], "-t") == 0) {
            MPVCore::TERMINAL = true;
        } else if (std::strcmp(argv[i], "-o") == 0) {
            const char* path = (i + 1 < argc) ? argv[++i] : "wiliwili.log";
            brls::Logger::setLogOutput(std::fopen(path, "w+"));
        }
    }

    // Initialize process resources without loading an account.
    ProgramConfig::instance().bootstrap();

    // Init the app and i18n
    if (!brls::Application::init()) {
        brls::Logger::error("Unable to init application");
        return EXIT_FAILURE;
    }

    // Return directly to the desktop when closing the application (only for NX)
    brls::Application::getPlatform()->exitToHomeMode(true);

    brls::Application::createWindow("wiliwili");
    brls::Logger::info("createWindow done");

    // Profile selection uses only built-in views.
    Register::initCustomView();

    brls::Application::getPlatform()->disableScreenDimming(false);

    auto openSelectedProfile = []() {
        Register::initCustomTheme();
        Register::initCustomStyle();
        if (brls::Application::getPlatform()->isApplicationMode()) {
            Intent::openMain();
        // Uncomment these lines to debug activities
        //        Intent::openBV("BV1Da411Y7U4");  // 弹幕防遮挡 (横屏)
        //        Intent::openBV("BV1iN4y1m7J3");  // 弹幕防遮挡 (竖屏)
        //        Intent::openBV("BV1kT4y1s7od");  // 高级弹幕 测试0
        //        Intent::openBV("BV1eN4y147bC");  // 高级弹幕 测试1
        //        Intent::openBV("BV16x411D7NK");  // 高级弹幕 测试2
        //        Intent::openBV("BV1uW411e7gt");  // bas 弹幕 (Bilibili Animation Script)
        //        Intent::openBV("BV1zb4y1j7vz");  // flv 模式报错：HTTP 424
        //        Intent::openBV("BV1jL41167ZG");  // 充电视频
        //        Intent::openBV("BV1dx411c7Av");  // flv拼接视频
        //        Intent::openBV("BV15z4y1Z734");  // 4K HDR 视频
        //        Intent::openBV("BV1qM4y1w716");  // 8K
        //        Intent::openBV("BV1PN4y1G7u2");  // up主视频自动跳转番剧
        //        Intent::openBV("BV1sK411s7zq");  // 多P视频测试
        //        Intent::openBV("BV1Cg411j76F");  // 多字幕测试
        //        Intent::openBV("BV1A44y1u7PF");  // 测试FFMPEG在switch上的bug（加载时间过长）
        //        Intent::openBV("BV1eD4y1b7Jv");  // 测试 MPV 在switch上的bug（长时间播放崩溃）
        //        Intent::openBV("BV1U3411c7Qx");  // 测试长标题
        //        Intent::openBV("BV1fG411W7Px");  // 测试弹幕
        //        Intent::openSeasonByEpId(323434);// 测试电影
        //        Intent::openLive(1942240);       // 测试直播
        //        Intent::openSearch("harry");     // 测试搜索影片
        //        Intent::openTVSearch();          // 测试TV搜索模式
        //        Intent::openHint();              // 应用开启教程页面
        //        Intent::openCollection("2511565362"); // 测试打开收藏夹
        //        Intent::openPgcFilter("/page/home/pgc/more?type=2&index_type=2&area=2&order=2&season_status=-1&season_status=3,6"); // 影片分类索引
        //        Intent::openSetting();  //  设置页面
        } else {
            Intent::openHint();
        }

        GA("open_app", {{"version", APPVersion::instance().getVersionStr()},
                        {"language", brls::Application::getLocale()},
                        {"window", fmt::format("{}x{}", brls::Application::windowWidth, brls::Application::windowHeight)}})
        APPVersion::instance().checkUpdate();
    };

    // Read the launch-preselected account before any other account-service
    // initialization; some systems only expose it during the first init.
    const std::string preferred = wiliwili::preferredSwitchAccountId();
    const auto accounts = wiliwili::listSwitchAccounts();
    if (!accounts.empty()) {
        std::vector<LocalProfile> bindings;
        bindings.reserve(accounts.size());
        for (const auto& account : accounts) {
            LocalProfile profile;
            profile.id = account.id;
            profile.displayName = account.nickname;
            profile.customName = true;
            bindings.push_back(std::move(profile));
        }
        ProgramConfig::instance().migrateLegacyProfilesToSystemAccounts(bindings, preferred);
        // No in-app picker: the Switch system selected/opened account decides
        // the local profile automatically. Use it directly after migration.
        const wiliwili::SwitchLocalAccount* chosen = nullptr;
        for (const auto& account : accounts) {
            if (account.id == preferred) {
                chosen = &account;
                break;
            }
        }
        if (!chosen) chosen = &accounts.front();
        brls::Logger::info("Switch accounts={} preferred={} chosen={}", accounts.size(), preferred,
                           chosen->id);
        if (!ProgramConfig::instance().selectSystemProfile(chosen->id, chosen->nickname)) {
            brls::Logger::error("Cannot select profile for Switch account {}", chosen->id);
            return EXIT_FAILURE;
        }
        openSelectedProfile();
    } else {
        // Desktop / emulator without Switch account services: enter the
        // last-used profile directly, with no in-app profile picker.
        const auto& profiles = ProgramConfig::instance().getProfiles();
        if (profiles.empty()) {
            brls::Logger::error("No usable local profile");
            return EXIT_FAILURE;
        }
        const std::string lastUsed = ProgramConfig::instance().getLastProfileId();
        std::string selected = profiles.front().id;
        for (const auto& profile : profiles) {
            if (profile.id == lastUsed) {
                selected = lastUsed;
                break;
            }
        }
        if (!ProgramConfig::instance().selectProfile(selected)) return EXIT_FAILURE;
        openSelectedProfile();
    }

    // Run the app
    // brls::Application::setLimitedFPS(60);
    while (brls::Application::mainLoop()) {
    }

    brls::Logger::info("mainLoop done");

    // Cleanup curl and Check whether restart is required
    ProgramConfig::instance().exit(argv);

    // Exit
    return EXIT_SUCCESS;
}

#ifdef __WINRT__
#include <borealis/core/main.hpp>
#endif
