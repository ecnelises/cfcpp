/* cf-test
purpose = "The rvalue-only signature moves the stored target into the call"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct X {
  int operator()() && noexcept { return 42; }
};
int main() {
  std::copyable_function<int() && noexcept> f = X{};
  return std::move(f)();
}
