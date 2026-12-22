/* cf-test
purpose = "The rvalue-only signature moves the stored target into the call"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct X {
  int operator()() && noexcept { return 42; }
};
int main() {
  std::move_only_function<int() && noexcept> f = X{};
  return std::move(f)();
}
