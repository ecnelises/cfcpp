/* cf-test
purpose = "A non-copyable callable does not meet the function target mandate"
clauses = ["func.wrap.func.con"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <functional>
struct F {
  F() = default;
  F(F &&) = default;
  F(const F &) = delete;
  int operator()() { return 42; }
};
int main() {
  std::function<int()> f = F{}; // cf-fail
  return f();
}
