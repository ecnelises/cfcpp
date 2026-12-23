/* cf-test
purpose = "Constant evaluation cannot perform a volatile lvalue-to-rvalue conversion"
clauses = ["class.mfct","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct S {
  int x;
  constexpr int f() volatile { return x; } // cf-fail
};
static_assert(S{42}.f() == 42);
