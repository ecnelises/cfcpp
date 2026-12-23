/* cf-test
purpose = "Default initialization produces an empty initializer list with equal endpoints"
clauses = ["support.initlist.cons","iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
int main() {
  std::initializer_list<int> x;
  return x.begin() == x.end() && std::empty(x) ? 42 : 0;
}
