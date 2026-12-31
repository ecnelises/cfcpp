/* cf-test
purpose = "Ignore an identically named member in a globally qualified call."
clauses = ["class.mem", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return ::missing(n); // cf-fail
  }
  static int missing(int x) { return x; }
};
int main() { return 42; }
