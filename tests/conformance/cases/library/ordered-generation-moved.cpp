/* cf-test
purpose = "Retain a new iterator across a move following node reinsertion."
clauses = ["set.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{20, 22};
  auto h = s.extract(20);
  auto p = s.insert(std::move(h)).position;
  std::set<int> t(std::move(s));
  return p == t.begin() ? *p + *t.rbegin() : 1;
}
