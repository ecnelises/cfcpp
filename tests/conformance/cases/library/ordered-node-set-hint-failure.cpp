/* cf-test
purpose = "Preserve the input node handle after failed hinted insertion."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> a{42}, b{42};
  auto h = a.extract(42);
  auto p = b.insert(b.begin(), std::move(h));
  return h && !b.empty() ? *p : 0;
}
