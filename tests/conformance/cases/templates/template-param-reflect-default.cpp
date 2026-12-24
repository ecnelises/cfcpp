/* cf-test
purpose = "Reflect the argument supplied by the template parameter default."
clauses = ["temp.arg.template", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr int value = sizeof(T);
template <template <class = long> auto V> consteval bool check() {
  return template_arguments_of(^^V<>)[0] == ^^long;
}
static_assert(check<value>());
int main() { return 42; }
