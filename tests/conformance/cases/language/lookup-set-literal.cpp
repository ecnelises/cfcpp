/* cf-test
purpose = "Distinguish string and numeric literal overloads in inline namespaces."
clauses = ["lex.ext", "over.literal", "namespace.def"]
mode = "run"
result = 42
*/
namespace units {
inline namespace text {
constexpr int operator""_v(const char *, decltype(sizeof(0)) n) { return n; }
} // namespace text
inline namespace number {
constexpr int operator""_v(unsigned long long i) { return i; }
} // namespace number
} // namespace units
using namespace units;
static_assert("xy"_v == 2);
int main() { return 40_v + "xy"_v; }
