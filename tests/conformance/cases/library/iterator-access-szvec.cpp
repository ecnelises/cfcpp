/* cf-test
purpose = "Container size and data access forward to the corresponding members"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
int main() {
  std::vector<int> v = {41, 1};
  return std::ssize(v) + std::size(v) + *std::data(v) - 3;
}
