/* cf-test
purpose = "Substitute a class value into an auto parameter"
clauses = ["meta.reflection.substitute", "meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <auto V> struct X {};
struct N {
  int x;
};
constexpr auto r = substitute(^^X, {reflect_constant(N{42})});
static_assert(r == ^^X<N{42}>);
int main() { return 42; }
