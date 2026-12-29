/* cf-test
purpose = "Require completeness for a fixed elaborated result in a member definition."
clauses = ["dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.incomplete"
*/
template<class T> struct X {
  struct S f() { // cf-fail
    return {};
  }
};
struct S {};
int main() { return 42; }
