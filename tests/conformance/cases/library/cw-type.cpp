/* cf-test
purpose = "The nested type aliases and the declared reference type describe the wrapped scalar"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
using C = std::constant_wrapper<42>;
static_assert(std::is_same_v<C::value_type, int>);
static_assert(std::is_same_v<C::type, C>);
static_assert(std::is_same_v<decltype(C::value), const int &>);
int main() { return C{}; }
