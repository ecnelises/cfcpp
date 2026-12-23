/* cf-test
purpose = "Traverse every element in an equivalent-key interval."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_multimap<int, int> m{{1, 20}, {1, 22}};
  auto r = m.equal_range(1);
  int n = 0;
  while (r.first != r.second)
    n += (r.first++)->second;
  return n;
}
