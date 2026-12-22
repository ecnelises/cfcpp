/* cf-test
purpose = "The target type and target pointer report the original function pointer"
clauses = ["func.wrap.func.targ"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int plus(int n) { return n + 1; }
int main() {
  std::function<int(int)> f = plus;
  auto p = f.target<decltype(&plus)>();
  return p && *p == &plus && f.target_type() == typeid(decltype(&plus)) ? f(41)
                                                                        : 0;
}
