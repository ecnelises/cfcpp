/* cf-test
purpose = "A parenthesized this expression remains a pointer prvalue."
clauses = ["expr.prim.this", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct T {
  int n;
  int value() {
    static_assert(std::is_same_v<decltype(this), T *>);
    static_assert(std::is_same_v<decltype((this)), T *>);
    return this->n;
  }
};
int main() {
  T t{42};
  return t.value();
}
