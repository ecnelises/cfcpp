/* cf-test
purpose = "Const accessors preserve the endpoints of a mutable vector"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
int main() {
  std::vector<int> v = {41, 1};
  return *std::cbegin(v) + std::cend(v)[-1];
}
