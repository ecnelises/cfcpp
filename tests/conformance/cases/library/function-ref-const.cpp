/* cf-test
purpose = "A const nonthrowing wrapper calls a const function object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
  int operator()() const noexcept { return n; }
};
int main() {
  const X x{42};
  std::function_ref<int() const noexcept> f = x;
  return f();
}
