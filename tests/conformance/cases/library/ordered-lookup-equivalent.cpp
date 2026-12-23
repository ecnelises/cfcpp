/* cf-test
purpose = "Use comparison equivalence even when integer keys differ."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
struct Abs {
  bool operator()(int x, int y) const {
    return (x < 0 ? -x : x) < (y < 0 ? -y : y);
  }
};
int main() {
  std::set<int, Abs> s;
  s.insert(42);
  s.insert(-42);
  return s.size() == 1 && s.contains(-42) ? *s.find(-42) : 0;
}
