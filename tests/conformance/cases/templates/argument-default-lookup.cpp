/* cf-test
purpose = "Lookup for a default argument uses the declaration context"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
constexpr int a = 42;
template <class T> constexpr int f(T, int b = a) { return b; }
int main() {
  int a = 0;
  return f(0);
}
