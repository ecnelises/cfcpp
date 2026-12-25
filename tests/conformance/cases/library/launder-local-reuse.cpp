/* cf-test
purpose = "A fresh pointer may refer to a newly constructed object in local storage."
clauses = ["ptr.launder", "basic.life"]
mode = "run"
result = 42
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  X first{0};
  auto next = new (&first) Y{42};
  return std::launder(next)->m;
}
