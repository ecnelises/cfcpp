/* cf-test
purpose = "Hexadecimal formatting handles normalized exponents, upper case, alternate form and rounded carries."
clauses = ["format.string.std","charconv.to.chars"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
int main() {
    return std::format("{:a} {:#.0A} {:.1a}", 42.0, 1.0f, 0x1.ffp+5) ==
           "1.5p+5 1.P+0 2.0p+5" ? 0 : 1;
}
