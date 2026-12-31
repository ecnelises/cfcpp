/* cf-test
purpose = "Check a direct call in an unused nested member."
clauses = ["class.nest", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  struct N {
    int g() { return missing(42); } // cf-fail
  };
  int f(T x) { return x; }
};
int main() { return 42; }
