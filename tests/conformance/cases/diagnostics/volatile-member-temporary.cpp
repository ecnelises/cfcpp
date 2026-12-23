/* cf-test
purpose = "Reject a temporary for a const volatile lvalue-qualified member"
clauses = ["class.mfct","over.match.funcs"]
mode = "diagnose"
code = "E.overload.none"
*/
struct S {
  int f() const volatile & { return 1; }
};
int main() { return S{}.f(); } // cf-fail
