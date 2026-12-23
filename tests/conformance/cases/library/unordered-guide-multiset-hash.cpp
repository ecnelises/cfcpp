/* cf-test
purpose = "Deduce a nondefault hasher from a constructor argument."
clauses = ["unord.multiset.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
struct H {
  int operator()(int k) const { return 0; }
};
int main() {
  int a[] = {20, 22};
  std::unordered_multiset s(a, a + 2, 9, H{});
  return s.bucket(20) == s.bucket(22) ? 42 : 1;
}
