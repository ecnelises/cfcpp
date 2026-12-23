/* cf-test
purpose = "Compare independently projected keys of unrelated types."
clauses = ["includes"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct A {
  int i;
};
struct B {
  long k;
};
int main() {
  A a[] = {{2}, {40}};
  B b[] = {{40}};
  return std::ranges::includes(a, b, {}, &A::i, &B::k) ? 42 : 1;
}
