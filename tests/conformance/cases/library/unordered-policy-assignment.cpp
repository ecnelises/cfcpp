/* cf-test
purpose = "Assign copies and then transfer their independent storage."
clauses = ["unord.set.cnstr","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
#include <utility>
int main() {
  std::unordered_set<int> s{1, 2}, t{42};
  s = t;
  std::unordered_set<int> u;
  u = std::move(s);
  t.erase(42);
  return *u.begin();
}
