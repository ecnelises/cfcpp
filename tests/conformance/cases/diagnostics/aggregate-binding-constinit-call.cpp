/* cf-test
purpose = "Reject a runtime call that initializes the referent of a constinit element."
clauses = ["dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
*/
int f() { return 42; }
struct R {
  const int &n;
};
constinit R r{f()}; // cf-fail
int main() { return r.n; }
