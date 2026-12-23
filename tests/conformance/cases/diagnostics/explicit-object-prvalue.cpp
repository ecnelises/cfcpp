/* cf-test
purpose = "Reject binding a prvalue to the mutable lvalue object"
clauses = ["dcl.fct","over.match.viable"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
struct S {
  void f(this S &);
};
int main() { S{}.f(); } // cf-fail
