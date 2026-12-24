/* cf-test
purpose = "Extract a class constant by value and by reference"
clauses = ["meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int n;
};
constexpr auto r = reflect_constant(X{42});
static_assert(extract<const X &>(r).n == 42);
static_assert(extract<X>(r).n == 42);
int main() { return 42; }
