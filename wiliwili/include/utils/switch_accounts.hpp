#pragma once

#include <string>
#include <vector>

namespace wiliwili {

// Profile ids become directory names. Accept the same safe ASCII subset as
// KazumiNX, including the hyphen used by Switch account keys (nx-<uid>).
bool isValidProfileId(const std::string& id);

// A local account on the Switch system. The id is shared with KazumiNX for the
// same system user (nx-<32 hex uid digits>) so both apps map consistently.
struct SwitchLocalAccount {
    std::string id;
    std::string nickname;
};

// Returns up to 8 Switch local accounts. Empty on desktop or when the account
// service is unavailable, so callers can fall back to local profile files.
std::vector<SwitchLocalAccount> listSwitchAccounts();

// The account selected at launch (or most recently opened), if available.
std::string preferredSwitchAccountId();

}  // namespace wiliwili
