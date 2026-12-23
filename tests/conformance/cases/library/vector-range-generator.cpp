/* cf-test
purpose = "Consume each single-pass generator just once across three range operations."
clauses = ["vector.cons","vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_generator = 202207}
*/
#include <vector>
#include <type_traits>
#include <generator>
std::generator<int> gen(int &n) {
  ++n;
  co_yield 40;
  co_yield 2;
}
int main() {
  int n = 0;
  std::vector<int> v(std::from_range, gen(n));
  v.append_range(gen(n));
  auto p = v.insert_range(v.begin() + 1, gen(n));
  return n == 3 && v.size() == 6 ? *p + v.back() : 1;
}
