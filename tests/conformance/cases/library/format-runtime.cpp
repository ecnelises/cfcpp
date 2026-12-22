/* cf-test
purpose = "A dynamic presentation mismatch throws format_error after a valid use of the same argument store."
clauses = ["format.error","format.functions","format.arguments"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
    int n = 42;
    auto store = std::make_format_args(n);
    if (std::vformat("x={}", store) != "x=42") return 1;
    try { std::vformat("{:s}", store); }
    catch (const std::format_error&) { return n; }
    return 2;
}
