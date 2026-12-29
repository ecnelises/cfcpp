/* cf-test
purpose = "Reject a cv-qualified nonmember friend."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;
struct A {
  friend F f; // cf-fail
};
int main() { return 42; }
