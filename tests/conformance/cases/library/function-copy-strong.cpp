/* cf-test
purpose = "Failed target copy preserves the original callable and propagates to the handler"
clauses = ["func.wrap.copy.ctor"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct F {
  int n;
  F(int x) : n(x) {}
  F(const F &) { throw 2; }
  int operator()() { return n; }
};
int main() {
  using W = std::copyable_function<int()>;
  W f(std::in_place_type<F>, 5);
  W g = []() { return 40; };
  try {
    g = f;
  } catch (int x) {
    return g() + x;
  }
  return 1;
}
