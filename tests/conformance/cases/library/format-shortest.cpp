/* cf-test
purpose = "Default floating formatting chooses the shorter form and prefers fixed on a tie."
clauses = ["format.string.std","charconv.to.chars"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
int main() {
    auto s = std::format("{} {} {} {} {}", 0.1f, 0.001, 0.0001, 10000.0, 100000.0);
    return s == "0.1 0.001 1e-04 10000 1e+05" ? 0 : 1;
}
