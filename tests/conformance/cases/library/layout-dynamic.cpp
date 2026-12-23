/* cf-test
purpose = "The same compiled member relation handles distinct runtime member selections."
clauses = ["meta.member","class.mem"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
#include <cstddef>
struct A {
  int x;
  int y;
};
struct B {
  int a;
  int b;
};
int test(int A::*x, int B::*y) {
  return std::is_corresponding_member(x, y) ? 42 : 0;
}
int main() { return test(&A::y, &B::b) + test(&A::x, &B::b); }
