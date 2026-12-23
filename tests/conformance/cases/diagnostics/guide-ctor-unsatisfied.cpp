/* cf-test
purpose = "An unsatisfied constructor constraint removes the implicit deduction guide."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Box {
  Box(T x)
    requires(sizeof(x) > 8)
  {}
};
int main() {
  Box b(1); // cf-fail
}
