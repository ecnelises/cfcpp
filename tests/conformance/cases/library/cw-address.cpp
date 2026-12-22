/* cf-test
purpose = "Taking the address of value yields a pointer to the wrapped scalar"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr auto p = &std::constant_wrapper<42>::value;
int main() { return *p; }
