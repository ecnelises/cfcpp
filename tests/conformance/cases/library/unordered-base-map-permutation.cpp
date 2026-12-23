/* cf-test
purpose = "Compare a permuted group of equivalent entries."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_multimap<int, int> m{{1, 20}, {1, 22}}, n{{1, 22}, {1, 20}};
  return m == n ? 42 : 1;
}
