/* cf-test
purpose = "Infinity is alphabetic and sign-aware zero padding does not pad infinities with zeroes."
clauses = ["format.string.std"]
mode = "run"
result = 0
hosted = true
*/
#include <bit>
#include <format>
int main() {
    double inf = std::bit_cast<double>(0x7ff0000000000000ull);
    return std::format("{:+08F} {:06e}", inf, -inf) == "    +INF   -inf" ? 0 : 1;
}
