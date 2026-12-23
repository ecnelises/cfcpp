/* cf-test
purpose = "Deduce a map hasher while retaining default equality."
clauses = ["unord.map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
struct H {
  int operator()(int k) const { return 0; }
};
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::unordered_map m(a, a + 2, 9, H{});
  return m[1] + m[2];
}
