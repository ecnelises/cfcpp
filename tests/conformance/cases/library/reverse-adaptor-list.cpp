/* cf-test
purpose = "Deduce elements in initializer list overloads of reverse access functions"
clauses = ["iterator.range"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  std::initializer_list<int> a{40, 2};
  return std::rend(a) - std::rbegin(a) == 2
             ? *std::rbegin({40, 2}) + *(std::crbegin(a) + 1)
             : 0;
}
