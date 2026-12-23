/* cf-test
purpose = "Consume a generator with a distinct sentinel once."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_generator = 202207}
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <generator>
std::generator<int> g() {
  co_yield 20;
  co_yield 22;
}
int main() {
  std::forward_list<int> l(std::from_range, g());
  return l.front() + *std::next(l.begin());
}
