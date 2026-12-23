/* cf-test
purpose = "Return two past-the-end iterators on short and nonmatching input"
clauses = ["func.search.default","func.search.bm","func.search.bmh"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
template <class S> bool check(const S &s, int *a) {
  auto x = s(a, a + 1);
  auto y = s(a, a + 4);
  auto z = s(a, a);
  return x.first == a + 1 && x.second == x.first && y.first == a + 4 &&
         y.second == y.first && z.first == a && z.second == a;
}
int main() {
  int p[] = {1, 2}, a[] = {1, 1, 1, 1};
  return check(std::default_searcher(p, p + 2), a) &&
                 check(std::boyer_moore_searcher(p, p + 2), a) &&
                 check(std::boyer_moore_horspool_searcher(p, p + 2), a)
             ? 42
             : 0;
}
