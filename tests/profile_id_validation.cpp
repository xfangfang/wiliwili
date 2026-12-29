#include "utils/switch_accounts.hpp"

int main() {
    if (!wiliwili::isValidProfileId("nx-0123456789abcdef0123456789abcdef")) return 1;
    if (!wiliwili::isValidProfileId("default")) return 2;
    if (!wiliwili::isValidProfileId("p1760000000-2")) return 3;
    if (!wiliwili::isValidProfileId("A_b-9")) return 4;
    if (wiliwili::isValidProfileId("")) return 5;
    if (wiliwili::isValidProfileId(".")) return 6;
    if (wiliwili::isValidProfileId("..")) return 7;
    if (wiliwili::isValidProfileId("../x")) return 8;
    if (wiliwili::isValidProfileId("a/b")) return 9;
    if (wiliwili::isValidProfileId("a\\b")) return 10;
    if (wiliwili::isValidProfileId("a b")) return 11;
    if (wiliwili::isValidProfileId(std::string(65, 'a'))) return 12;
    if (!wiliwili::isValidProfileId(std::string(64, 'a'))) return 13;
    return 0;
}
