/* cf-test
purpose = "Reconstruct the nested return type and check all return statements."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
#include <type_traits>
auto **choose(int **x, int **y, bool first) {
  if (first)
    return x;
  return y;
}
int main() {
  int v = 42;
  int *p = &v;
  static_assert(std::is_same_v<decltype(choose(&p, &p, true)), int **>);
  return **choose(nullptr, &p, false);
}
