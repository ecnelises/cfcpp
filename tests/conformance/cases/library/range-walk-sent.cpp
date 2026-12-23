/* cf-test
purpose = "Count steps to a distinct sentinel with no distance operator"
clauses = ["range.iter.op.advance","range.iter.op.distance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct End {
  int *p;
  friend bool operator==(int *x, End y) { return x == y.p; }
};
struct R {
  int a[3] = {42};
  int *begin() { return a; }
  End end() { return {a + 3}; }
};
int main() {
  R r;
  auto i = r.begin();
  auto e = r.end();
  auto n = std::ranges::advance(i, 6, e);
  return i == e && n == 3 && std::ranges::distance(r) == 3 &&
                 std::ranges::distance(r.begin(), e) == 3
             ? *r.begin()
             : 0;
}
