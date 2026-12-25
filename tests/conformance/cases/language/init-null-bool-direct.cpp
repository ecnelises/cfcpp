/* cf-test
purpose = "Direct bool initialization of a nullptr_t value produces false and evaluates the operand once."
clauses = ["dcl.init", "conv.lval", "conv.bool"]
mode = "run"
result = 42
*/
using Null = decltype(nullptr);
Null get(int& count) { ++count; return nullptr; }
int main() {
  Null n;
  int calls = 0;
  const bool a(n);
  bool b(get(calls));
  bool c{get(calls)};
  bool d = static_cast<bool>(get(calls));
  bool e = bool{get(calls)};
  return !a && !b && !c && !d && !e && calls == 4 ? 42 : calls;
}
