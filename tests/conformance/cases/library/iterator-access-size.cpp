/* cf-test
purpose = "Array overloads expose extent, signed extent and data address"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
int main() {
  int a[4]{};
  return std::size(a) == 4 && std::ssize(a) == 4 && !std::empty(a) &&
                 std::data(a) == a
             ? 42
             : 0;
}
