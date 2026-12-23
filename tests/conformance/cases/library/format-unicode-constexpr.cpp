/* cf-test
purpose = "Constant evaluation reads width, boundary and escape properties."
clauses = ["format.string.std", "format.functions", "format.string.escaped"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
static_assert(std::format("{:🤡>4.1}", "🇨🇳x") == "🤡🤡🤡🇨🇳");
static_assert(std::format(L"{:✨<3.2}", L"👨‍👧‍👦abc") ==
              L"👨‍👧‍👦✨");
static_assert(std::format("{:?}", "\xe2\x80\xa8") == "\"\\u{2028}\"");
int main() { return 42; }
