/* cf-test
purpose = "Copy construction of a mutable functor preserves its state"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct Add {
  int n;
  int operator()(int x) { return n += x; }
};
int main() {
  std::copyable_function<int(int)> f = Add{40};
  auto g = f;
  return g(2);
}
