/* cf-test
purpose = "A bound lvalue-qualified call operator determines the remaining arguments"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
  int operator()(int i) & { return n += i; }
};
int main() {
  X x{40};
  std::function_ref f(std::cw<&X::operator()>, x);
  return f(2);
}
