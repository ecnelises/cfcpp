/* cf-test
purpose = "An unqualified static member call inside a runtime function can appear in a constant expression"
clauses = ["class.static.mfct","expr.const"]
mode = "run"
result = 42
*/
struct Object {
  template <class T> static constexpr bool ok() { return sizeof(T) == 4; }
  int f() {
    if constexpr (ok<int>())
      return 42;
    else
      return 1;
  }
};
int main() { return Object{}.f(); }
