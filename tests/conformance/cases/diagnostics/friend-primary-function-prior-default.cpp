/* cf-test
purpose = "Reject a friend supplying a template default after an earlier declaration."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int f(T);
struct X {
  template<class T = int> friend int f(T) { // cf-fail
    return 42;
  }
};
int main() { return f(2); }
