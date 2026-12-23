/* cf-test
purpose = "Count equivalent values in a multiset."
clauses = ["multiset.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> s{21, 21, 7};
  return s.count(21) == 2 ? *s.find(21) * 2 : 1;
}
