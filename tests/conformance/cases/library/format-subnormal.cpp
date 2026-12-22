/* cf-test
purpose = "The smallest positive binary64 subnormal has a one-digit round-tripping significand."
clauses = ["format.string.std","charconv.to.chars"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
#include <bit>
int main() {
    return std::format("{}", std::bit_cast<double>(1ull)) == "5e-324" ? 0 : 1;
}
