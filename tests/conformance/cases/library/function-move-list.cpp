/* cf-test
purpose = "The in-place initializer list precedes trailing constructor arguments"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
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
  std::move_only_function<int()> f(std::in_place_type<F>, {1, 2}, 39);
  return f();
}
