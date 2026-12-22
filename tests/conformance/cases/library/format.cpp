/* cf-test
purpose = "format replaces automatic argument identifiers and preserves escaped braces."
clauses = ["format.functions"]
mode = "run"
result = 0
hosted = true
*/
#include <format>
#include <string>
int main() {
    return std::format("{{{}}}", 42) == "{42}" ? 0 : 1;
}
