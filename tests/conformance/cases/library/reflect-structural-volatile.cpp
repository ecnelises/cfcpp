/* cf-test
purpose = "Only a union with a nonvolatile alternative can contain a volatile member"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
  volatile int member[2][3];
};
struct T {
  const volatile S *p;
};
union U {
  volatile int x;
};
union V {
  volatile int x;
  double y;
};
static_assert(!std::is_structural_v<S>);
static_assert(std::is_structural_v<T>);
static_assert(!std::is_structural_v<U>);
static_assert(std::is_structural_v<V>);
int main() { return 42; }
