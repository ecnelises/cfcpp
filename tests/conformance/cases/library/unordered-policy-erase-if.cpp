/* cf-test
purpose = "Count keys removed by the nonmember erase operation."
clauses = ["unord.set.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s{42, 3, 7};
  auto n = std::erase_if(s, [](int x) { return x % 2; });
  return n == 2 ? *s.begin() : 1;
}
