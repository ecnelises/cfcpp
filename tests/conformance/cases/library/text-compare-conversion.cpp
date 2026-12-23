/* cf-test
purpose = "Deduce view comparisons from one argument and convert the other operand."
clauses = ["string.view.comparison", "string.cmp", "over.match.oper"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
struct Word {
  const char *text;
  constexpr operator std::string_view() const { return text; }
};
constexpr std::string_view v("ab");
constexpr Word x{"ab"};
constexpr Word y{"abc"};
static_assert(x == v && v == x && !(x != v) && !(v != x));
static_assert(y != v && v != y && !(y == v) && !(v == y));
static_assert(v < y && y > v && v <= x && x >= v);
static_assert(std::operator==(v, x) && std::operator<=>(v, "ab") == 0);
int main() { return "ab" == v && "abc" > v && v != "ac" ? 42 : 1; }
