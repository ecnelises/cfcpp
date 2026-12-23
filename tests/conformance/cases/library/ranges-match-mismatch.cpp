/* cf-test
purpose = "Return the first mismatching positions with heterogeneous values."
clauses = ["mismatch"]
mode = "run"
result = 42
hosted = true
[cxx26]
clauses = ["alg.mismatch"]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 9};
  long b[] = {2, 41};
  auto [i, j] = std::ranges::mismatch(a, b);
  return i == a + 1 && j == b + 1 ? *i + 2 : 1;
}
