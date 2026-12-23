/* cf-test
purpose = "Obtain the distance of a sized range without evaluating begin or end"
clauses = ["range.iter.op.distance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct R {
  int a[2] = {42};
  int calls = 0;
  int *begin() {
    ++calls;
    return a;
  }
  int *end() {
    ++calls;
    return a + 2;
  }
  int size() const { return 2; }
};
int main() {
  R r;
  auto n = std::ranges::distance(r);
  return n == 2 && r.calls == 0 ? r.a[0] : 0;
}
