/* cf-test
purpose = "Keep a single-pass stream value across input advancement in exclusive_scan."
clauses = ["exclusive.scan","istream.iterator"]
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
  std::istringstream in("5 35 7");
  std::istream_iterator<int> begin(in);
  std::istream_iterator<int> end;
  int a[3];
  auto p = std::exclusive_scan(begin, end, a, 2);
  return p == a + 3 && a[0] == 2 && a[1] == 7 ? a[2] : 1;
}
