/* cf-test
purpose = "Detect different multiplicities of mapped values within a group."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_multimap<int, int> m{{1, 20}, {1, 22}}, n{{1, 20}, {1, 20}};
  return m != n ? 42 : 1;
}
