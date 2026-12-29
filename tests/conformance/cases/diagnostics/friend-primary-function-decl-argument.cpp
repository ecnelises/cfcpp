/* cf-test
purpose = "Reject a default function argument on a nondefining friend."
clauses = ["temp.param", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> friend int f(T, int = 1); // cf-fail
};
int main() { return 42; }
