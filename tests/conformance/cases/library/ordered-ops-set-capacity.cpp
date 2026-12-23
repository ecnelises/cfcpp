/* cf-test
purpose = "Start empty and reuse the header after clearing."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s;
  if (s.max_size() < 42 || s.size() || s.begin() != s.end())
    return 1;
  s.emplace(42);
  s.clear();
  s.insert(42);
  return *s.begin();
}
