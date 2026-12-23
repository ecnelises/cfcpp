/* cf-test
purpose = "Apply the binary predicate once per adjacent candidate."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 21, 22, 23};
  int k = 0;
  auto n = l.unique([&](int a, int b) {
    ++k;
    return a / 2 == b / 2;
  });
  return n == 2 && k == 3 ? l.front() + *std::next(l.begin()) : 1;
}
