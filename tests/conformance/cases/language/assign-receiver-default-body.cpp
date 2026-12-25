/* cf-test
purpose = "An explicit rvalue assignment still defines its own defaulted body even when an lvalue overload is a better match for a subobject."
clauses = ["class.copy.assign", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X& operator=(const X&) && = default;
  X& operator=(const X&) & { n = 3; return *this; }
};
int main() {
  X a{}, b{42};
  static_cast<X&&>(a) = b;
  return a.n;
}
