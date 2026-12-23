/* cf-test
purpose = "Reuse a hinted node on duplicate emplacement."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{22};
  auto i = s.insert(s.cbegin(), 20);
  auto k = s.emplace_hint(s.end(), 22);
  return *i + *k;
}
