/* cf-test
purpose = "Deduce the comparator alongside a braced set argument."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
int main() {
  std::set s({20, 42}, std::greater<int>{});
  return *s.begin();
}
