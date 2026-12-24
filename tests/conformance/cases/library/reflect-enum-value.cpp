/* cf-test
purpose = "An enumerator and its constant have the same value"
clauses = ["meta.reflection.result", "meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
enum class E { val = 42 };
constexpr auto r = ^^E::val;
static_assert(extract<E>(r) == E::val);
static_assert(constant_of(r) == reflect_constant(E::val));
int main() { return 42; }
