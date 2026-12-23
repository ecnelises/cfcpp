/* cf-test
purpose = "Escalate a constructor instantiated from a constexpr template definition."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> struct S {
  int v;
  constexpr S(T t) : v(twice(t)) {}
};
int main() { return S<int>(21).v; }
