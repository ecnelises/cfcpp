/* cf-test
purpose = "Apply unary operations to the saved stream element and exclude the current term."
clauses = ["transform.exclusive.scan","istream.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <sstream>
int main() {
  std::istringstream in("4 5 6");
  std::istream_iterator<int> begin(in);
  std::istream_iterator<int> end;
  int a[3];
  auto p = std::transform_exclusive_scan(begin, end, a, 1, std::plus<>{},
                                         [](int x) { return x * x; });
  return p == a + 3 && a[0] == 1 && a[1] == 17 ? a[2] : 1;
}
