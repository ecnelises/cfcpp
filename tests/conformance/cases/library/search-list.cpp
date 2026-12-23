/* cf-test
purpose = "Use the iterator value type for a braced repetition key"
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
struct V {
  int i;
  bool operator==(const V &) const = default;
};
int main() {
  V a[] = {{1}, {2}, {2}};
  return std::search_n(a, a + 3, 2, {2}) == a + 1 ? 42 : 0;
}
