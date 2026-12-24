/* cf-test
purpose = "A non-static member call uses its implicit object even for a constant member function."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
struct A {
  constexpr int value() const { return 42; }
};
int main() {
  constexpr A x{};
  int read(int n = x.value()); // cf-fail
  return 42;
}
