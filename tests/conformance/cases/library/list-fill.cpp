/* cf-test
purpose = "Copy a value into a fixed number of nodes."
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
  std::list<int> l(3, 14);
  int n = 0;
  for (int x : l)
    n += x;
  return n;
}
