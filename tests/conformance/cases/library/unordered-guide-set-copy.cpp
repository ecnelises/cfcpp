/* cf-test
purpose = "Copy-deduce a set with an allocator argument."
clauses = ["unord.set.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
#include <memory>
int main() {
  std::unordered_set<int> s{42};
  std::unordered_set t(s, std::allocator<int>{});
  return *t.begin();
}
