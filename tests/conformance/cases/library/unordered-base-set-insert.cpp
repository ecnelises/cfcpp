/* cf-test
purpose = "Insert a single set element and observe its value."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s;
  s.insert(42);
  return *s.begin();
}
