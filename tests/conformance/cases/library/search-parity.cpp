/* cf-test
purpose = "Observe the predicate bound when hashing parity classes"
clauses = ["func.search.bm","func.search.bmh"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Hash {
  std::size_t operator()(int i) const { return i % 2; }
};
struct Eq {
  int *count;
  bool operator()(int a, int b) const {
    ++*count;
    return a % 2 == b % 2;
  }
};
template <class S> bool check(const S &s, int *a, int &count) {
  count = 0;
  auto r = s(a, a + 8);
  return r.first == a + 4 && r.second == a + 8 && count <= 32;
}
int main() {
  int p[] = {9, 4, 1, 6}, a[] = {3, 4, 2, 0, 1, 8, 7, 0};
  int n = 0;
  return check(std::boyer_moore_searcher(p, p + 4, Hash{}, Eq{&n}), a, n) &&
                 check(std::boyer_moore_horspool_searcher(p, p + 4, Hash{},
                                                          Eq{&n}),
                       a, n)
             ? 42
             : 0;
}
