#include <iostream>
#include <string_view>
constexpr int find_name() {
    std::string_view v = "hello world";
    v.remove_prefix(6);
    return v.starts_with("wo") && v.ends_with('d') && v.substr(1, 3) == "orl" ? v.find("ld") : 77;
}
static_assert(find_name() == 3);
int main() {
    std::string_view v = "hello world";
    std::cout << v.substr(6) << ' ' << find_name() << '\n';
}
