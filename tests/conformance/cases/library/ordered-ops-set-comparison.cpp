/* cf-test
purpose = "Compare sequences lexicographically in iteration order."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{20, 22}, t{20}, u{22, 20};
  return s == u && s != t && (s <=> t) > 0 && t < s ? 42 : 1;
}
