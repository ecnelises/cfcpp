/* cf-test
purpose = "Keep the class elements of a constexpr list member addressable."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct I {
  int x;
};
struct S {
  std::initializer_list<I> values;
};
inline constexpr S a{{{3}, {42}}};
static_assert(a.values.begin()[1].x == 42);
int main() { return a.values.begin()[1].x; }
