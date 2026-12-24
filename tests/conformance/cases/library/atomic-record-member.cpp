/* cf-test
purpose = "Publish member function pointers and compare both components."
clauses = ["atomics.types.operations", "expr.mptr.oper"]
mode = "run"
result = 42
*/
#include <atomic>
struct S {
  int f() { return 42; }
  int g() { return 1; }
};
int main() {
  using P = int (S::*)();
  std::atomic<P> v(&S::f);
  P expected = &S::g;
  if (v.compare_exchange_strong(expected, nullptr))
    return 1;
  S s;
  return (s.*expected)();
}
