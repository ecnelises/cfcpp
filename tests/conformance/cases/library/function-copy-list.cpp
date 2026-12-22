/* cf-test
purpose = "The in-place initializer list precedes trailing constructor arguments"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct F {
  int n;
  F(std::initializer_list<int> x, int k) : n(k) {
    for (auto v : x)
      n += v;
  }
  int operator()() { return n; }
};
int main() {
  std::copyable_function<int()> f(std::in_place_type<F>, {1, 2}, 39);
  return f();
}
