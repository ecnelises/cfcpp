/* cf-test
purpose = "Array container accessors preserve the half-open range"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
#include <array>
int main() {
  std::array<int, 2> a{40, 2};
  return *std::begin(a) + std::end(a)[-1];
}
