/* cf-test
purpose = "Reflect a specialization of a bound variable template."
clauses = ["temp.arg.template", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr int value = sizeof(T);
template <template <class> auto V> consteval bool check() {
  return ^^V<int> == ^^value<int> &&template_of(^^V<char>) == ^^value;
}
static_assert(check<value>());
int main() { return 42; }
