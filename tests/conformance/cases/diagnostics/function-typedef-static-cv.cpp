/* cf-test
purpose = "Reject a cv-qualified static member function."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

struct S {
  static F f; // cf-fail
};
int main() { return 42; }
