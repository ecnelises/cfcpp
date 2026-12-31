/* cf-test
purpose = "Check the body after a parenthesized member initializer."
clauses = ["class.mem", "class.base.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int v;
  S(T x) : v(x) {
    int y = 42;
    missing(y); // cf-fail
  }
};
int main() { return 42; }
