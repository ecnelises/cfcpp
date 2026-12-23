/* cf-test
purpose = "Keep an iterator valid below the reserved insertion threshold."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s;
  s.reserve(4);
  auto i = s.insert(20).first;
  s.emplace(22);
  return *i + *s.find(22);
}
