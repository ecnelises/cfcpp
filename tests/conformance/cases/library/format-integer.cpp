/* cf-test
purpose = "Sign, alternate base, zero padding and center fill interact with manual indices."
clauses = ["format.string.std","format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
    auto text = std::format("{1:*^5} {0:#08X} {0:+d} {0:#b}",42,'x');
    return text == "**x** 0X00002A +42 0b101010" ? 42 : 1;
}
