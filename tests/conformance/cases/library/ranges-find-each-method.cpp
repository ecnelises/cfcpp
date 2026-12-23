/* cf-test
purpose = "Apply a non-static member function to each range element."
clauses = ["alg.foreach"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int n;
  void inc() { ++n; }
};
int main() {
  S a[] = {{39}, {1}};
  std::ranges::for_each(a, &S::inc);
  return a[0].n + a[1].n;
}
