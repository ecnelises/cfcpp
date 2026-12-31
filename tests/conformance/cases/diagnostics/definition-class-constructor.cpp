/* cf-test
purpose = "Check a fixed call in an unused constructor."
clauses = ["class.mem"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  S(T x) {
    int y = 42;
    missing(y); // cf-fail
  }
};
int main() { return 42; }
