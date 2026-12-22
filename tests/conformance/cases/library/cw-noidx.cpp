/* cf-test
purpose = "A scalar without subscripting fails substitution for the subscript operator"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
template <class T>
concept HasIndex = requires(T t) { t[1]; };
static_assert(!HasIndex<std::constant_wrapper<42>>);
int main() { return 42; }
