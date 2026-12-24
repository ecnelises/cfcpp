/* cf-test
purpose = "Reflect the variable template denoted by a template parameter."
clauses = ["temp.arg.template", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr int value = sizeof(T);
template <template <class> auto V> consteval bool check() {
  return is_variable_template(^^V) && ^^V == ^^value;
}
static_assert(check<value>());
int main() { return 42; }
