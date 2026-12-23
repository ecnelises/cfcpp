/* cf-test
purpose = "Match the empty pattern at the start of the supplied range"
clauses = ["func.search.default","func.search.bm","func.search.bmh"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
template <class S> bool check(const S &s, int *a) {
  auto r = s(a, a + 2);
  return r.first == a && r.second == a;
}
int main() {
  int a[] = {42, 0};
  return check(std::default_searcher(a, a), a) &&
                 check(std::boyer_moore_searcher(a, a), a) &&
                 check(std::boyer_moore_horspool_searcher(a, a), a)
             ? 42
             : 0;
}
