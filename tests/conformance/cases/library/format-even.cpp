/* cf-test
purpose = "Rounding to a requested decimal precision uses nearest even, including carry and negative zero."
clauses = ["format.string.std","charconv.to.chars"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
int main() {
    auto s = std::format("{:.0f} {:.0f} {:.1f} {:.2f} {:+07.1f}", 2.5, 3.5, 1.25, 9.999, -0.0);
    return s == "2 4 1.2 10.00 -0000.0" ? 0 : 1;
}
