/* cf-test
purpose = "Compute a count and advance to a sized heterogeneous sentinel"
clauses = ["range.iter.op.advance","range.iter.op.distance","counted.iter.nav"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 2);
  auto s = std::default_sentinel;
  auto n = std::ranges::distance(i, s);
  auto r = std::ranges::advance(i, 5, s);
  return n == 2 && r == 3 && i == s ? *std::ranges::prev(i) : 0;
}
