/* cf-test
purpose = "Only scientific format requires an exponent, and fixed format stops before it."
clauses = ["charconv.from.chars"]
mode = "run"
reference_requires = { __cpp_lib_to_chars = 201611 }
result = 0
*/
#include <charconv>
int main() {
    const char input[] = "1.25e+";
    double d = 42;
    auto a = std::from_chars(input, input + 6, d, std::chars_format::scientific);
    if (a.ec != std::errc::invalid_argument || a.ptr != input || d != 42) return 1;
    auto b = std::from_chars(input, input + 6, d);
    if (b.ec != std::errc{} || b.ptr != input + 4 || d != 1.25) return 2;
    const char second[] = "1e3";
    auto c = std::from_chars(second, second + 3, d, std::chars_format::fixed);
    return c.ec == std::errc{} && c.ptr == second + 1 && d == 1 ? 0 : 3;
}
