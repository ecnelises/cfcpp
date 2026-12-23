/* cf-test
purpose = "Preserve a match when every pattern element hashes to zero"
clauses = ["func.search.bm"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct H {
  std::size_t operator()(int v) const { return 0; }
};
int main() {
  int p[]{2, 3}, t[]{2, 2, 2, 3};
  std::boyer_moore_searcher s(p, p + 2, H{});
  auto r = s(t, t + 4);
  return r.first == t + 2 ? 42 : 0;
}
