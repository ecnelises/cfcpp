/* cf-test
purpose = "Take the signed distance of an array or a pair of random-access iterators"
clauses = ["range.iter.op.distance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {1, 2, 3};
  return std::ranges::distance(a, a + 3) == 3 &&
                 std::ranges::distance(a) == 3 &&
                 std::ranges::distance(a + 2, a + 1) == -1
             ? 42
             : 0;
}
static_assert(f() == 42);
int main() { return f(); }
