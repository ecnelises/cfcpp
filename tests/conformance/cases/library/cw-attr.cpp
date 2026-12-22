/* cf-test
purpose = "Ordinary arithmetic values have no usable pseudo-increment"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
template <class T>
concept CanPre = requires(T a) { ++a; };
static_assert(!CanPre<std::constant_wrapper<1>>);
int main() { return 42; }
