/* cf-test
purpose = "The signature determines the cv-qualification used to call a borrowed object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct T {
  int a;
  int operator()(int i) { return a += i; }
  int operator()(int i) const { return a - i; }
};
int main() {
  T t{40};
  const std::function_ref<int(int)> f = t;
  std::function_ref<int(int) const> g = t;
  return f(3) == 43 ? g(1) : 0;
}
