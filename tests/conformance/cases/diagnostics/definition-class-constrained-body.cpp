/* cf-test
purpose = "Check the body after a dependent requires-clause."
clauses = ["class.mem", "temp.constr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x)
    requires(sizeof(T) > 0)
  {
    int n = x;
    return missing(n); // cf-fail
  }
};
int main() { return 42; }
