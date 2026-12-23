/* cf-test
purpose = "Advance an iterator up to the exchanged end sentinel."
clauses = ["set.overview","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <iterator>
#include <utility>
int main() {
  std::set<int> s{20, 22}, t{3};
  auto p = s.begin();
  std::swap(s, t);
  return p == t.begin() && std::next(p, 2) == t.end() ? *p + *t.rbegin() : 0;
}
