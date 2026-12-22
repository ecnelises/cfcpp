#include <iostream>
#include <string>
constexpr int run() {
    std::string a = "hello";
    auto b = a + " world";
    if (!b.ends_with("world")) return 0;
    return b.size() + b.find("world");
}
static_assert(run() == 17);
static_assert(std::string("hi").size() == 2);
constexpr int size_after_copy(std::string copy) {
    copy += 'a';
    return copy.size();
}
constexpr bool check() {
    std::string original = "abc";
    if (size_after_copy(original) != 4) return false;
    if (size_after_copy(std::string("abcd")) != 5) return false;
    return original == "abc";
}
static_assert(check());
int main() {
    std::string s = "cfcpp";
    s += '!';
    std::cout << s << " value = " << std::to_string(-42) << std::endl;
}
