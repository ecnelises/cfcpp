/* cf-test
purpose = "Reject a pointer to an immediate non-static member function."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
struct S {
  consteval int f(int n) { return n; }
};
auto p = &S::f; // cf-fail
