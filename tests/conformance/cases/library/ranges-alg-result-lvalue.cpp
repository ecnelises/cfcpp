/* cf-test
purpose = "Convert a result from a const lvalue to const-qualified iterators."
clauses = ["algorithms.results"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int i = 42;
  std::ranges::copy_result<int *, int *> r{&i, &i};
  std::ranges::in_out_result<const int *, const int *> s = r;
  return *s.out;
}
