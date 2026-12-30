/* cf-test
purpose = "Differing second members leave the common first member available."
clauses = ["meta.member", "class.mem"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int x;
  double y;
};
struct B {
  int n;
  int m;
};
int main() {
  return (!std::is_corresponding_member(&A::y, &B::m) &&
          std::is_corresponding_member(&A::x, &B::n))
             ? 42
             : 1;
}
