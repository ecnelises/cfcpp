/* cf-test
purpose = "Null data and function member pointer conversions evaluate their nullptr_t source."
clauses = ["conv.mem", "conv.lval", "expr.call"]
mode = "run"
result = 42
*/
struct C { int n; void f(); };
using Null = decltype(nullptr);
Null produce(int& count) { ++count; return nullptr; }
Null& select(Null& n, int& count) { ++count; return n; }
int main() {
  int calls = 0;
  Null n;
  int C::* data = produce(calls);
  void (C::*method)() = produce(calls);
  int C::*other = select(n, calls);
  if (data || method || other) return 0;
  return 39 + calls;
}
