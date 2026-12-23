/* cf-test
purpose = "Deduce a list from brace-enclosed elements."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list l{20, 22};
  return l.size() == 2 ? l.front() + l.back() : 1;
}
