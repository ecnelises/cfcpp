/* cf-test
purpose = "Permit discarded uses of both an undefined static method and data member."
clauses = ["basic.def.odr", "class.static"]
mode = "run"
result = 42
*/
struct S {
  static void f();
  static int n;
};
int main() {
  if constexpr (false) {
    S::f();
    return S::n;
  }
  return 42;
}
