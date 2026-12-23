/* cf-test
purpose = "Prepend a single-pass generator without reversing its sequence."
clauses = ["deque.modifiers","coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_generator = 202207}
*/
#include <deque>
#include <generator>
std::generator<int> g() {
  co_yield 10;
  co_yield 12;
}
int main() {
  std::deque<int> d{20};
  d.prepend_range(g());
  return d[0] == 10 && d[1] == 12 ? d[0] + d[1] + d[2] : 1;
}
