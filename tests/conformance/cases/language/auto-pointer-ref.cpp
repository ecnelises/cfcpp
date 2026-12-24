/* cf-test
purpose = "Retain the address of a pointer when auto is nested in a reference declarator."
clauses = ["dcl.type.auto.deduct", "dcl.ptr", "dcl.ref"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int x = 1, y = 42;
  int *p = &x;
  auto *&ref = p;
  static_assert(std::is_same_v<decltype(ref), int *&>);
  ref = &y;
  return *p;
}
