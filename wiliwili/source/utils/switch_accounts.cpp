#include "utils/switch_accounts.hpp"

#include <cstdio>
#include <cstring>
#include <utility>

#ifdef __SWITCH__
#include <switch.h>
#endif

namespace wiliwili {

bool isValidProfileId(const std::string& id) {
    if (id.empty() || id.size() > 64) return false;
    for (unsigned char ch : id) {
        const bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                        (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        if (!ok) return false;
    }
    return id != "." && id != "..";
}

namespace {

#ifdef __SWITCH__
std::string accountKey(const AccountUid& uid) {
    char buffer[48] = {};
    std::snprintf(buffer, sizeof(buffer), "nx-%016llx%016llx",
                  static_cast<unsigned long long>(uid.uid[0]),
                  static_cast<unsigned long long>(uid.uid[1]));
    return buffer;
}

std::string nicknameFromBase(const AccountProfileBase& base) {
    return std::string(base.nickname, strnlen(base.nickname, sizeof(base.nickname)));
}
#endif

}  // namespace

#ifdef __SWITCH__
std::vector<SwitchLocalAccount> listSwitchAccounts() {
    std::vector<SwitchLocalAccount> accounts;
    if (R_FAILED(accountInitialize(AccountServiceType_Application))) return accounts;
    AccountUid uids[ACC_USER_LIST_SIZE] = {};
    s32 total = 0;
    if (R_SUCCEEDED(accountListAllUsers(uids, ACC_USER_LIST_SIZE, &total))) {
        if (total > ACC_USER_LIST_SIZE) total = ACC_USER_LIST_SIZE;
        for (s32 i = 0; i < total; ++i) {
            if (!accountUidIsValid(&uids[i])) continue;
            SwitchLocalAccount account;
            account.id = accountKey(uids[i]);
            AccountProfile profile = {};
            AccountProfileBase base = {};
            if (R_SUCCEEDED(accountGetProfile(&profile, uids[i]))) {
                if (R_SUCCEEDED(accountProfileGet(&profile, nullptr, &base)))
                    account.nickname = nicknameFromBase(base);
                accountProfileClose(&profile);
            }
            accounts.push_back(std::move(account));
        }
    }
    accountExit();
    return accounts;
}

std::string preferredSwitchAccountId() {
    if (R_FAILED(accountInitialize(AccountServiceType_Application))) return {};
    AccountUid uid = {};
    Result rc = accountGetPreselectedUser(&uid);
    if (R_FAILED(rc) || !accountUidIsValid(&uid)) rc = accountGetLastOpenedUser(&uid);
    if (R_FAILED(rc) || !accountUidIsValid(&uid)) {
        accountExit();
        return {};
    }
    const std::string key = accountKey(uid);
    accountExit();
    return key;
}
#else
std::vector<SwitchLocalAccount> listSwitchAccounts() { return {}; }
std::string preferredSwitchAccountId() { return {}; }
#endif

}  // namespace wiliwili
