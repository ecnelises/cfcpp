/* cf-test
purpose = "The general format uses the rounded exponent and retains zeros in alternate form."
clauses = ["format.string.std"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
int main() {
    auto s = std::format("{:#.3g} {:.3G} {:.{}e}", 0.0001, 999.99, 12.5, 3);
    return s == "0.000100 1E+03 1.250e+01" ? 0 : 1;
}
