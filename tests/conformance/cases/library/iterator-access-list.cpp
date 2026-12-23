/* cf-test
purpose = "Nonmember data and begin can access an initializer list"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
int main() {
  std::initializer_list<int> x{1, 41};
  return *std::begin(x) + std::data(x)[1];
}
