/* cf-test
purpose = "Deduce a set from two iterators."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  int a[] = {22, 20};
  std::set s(a, a + 2);
  return *s.begin() + *s.rbegin();
}
