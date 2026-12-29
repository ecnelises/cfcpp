/* cf-test
purpose = "Reject a default template argument on a nondefining friend."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T = int> friend int f(T); // cf-fail
};
int main() { return 42; }
