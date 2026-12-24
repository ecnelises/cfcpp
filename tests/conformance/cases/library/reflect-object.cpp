/* cf-test
purpose = "Distinguish a constant object from its source"
clauses = ["meta.reflection.result", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int n;
};
constexpr X x{42};
constexpr auto r = reflect_constant(x);
static_assert(is_object(r));
static_assert(r != reflect_object(x));
static_assert(r == constant_of(^^x));
int main() { return [:r:].n; }
