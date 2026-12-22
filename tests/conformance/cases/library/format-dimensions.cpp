/* cf-test
purpose = "Nested fields provide width and precision without disturbing automatic indexing."
clauses = ["format.string.std"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
    auto text = std::format("{:>{}.{}} {}", "abcdef", 6, 3, true);
    return text == "   abc true" ? 42 : 1;
}
