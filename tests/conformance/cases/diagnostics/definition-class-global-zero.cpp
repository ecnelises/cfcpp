/* cf-test
purpose = "Qualify an empty call in the global namespace."
clauses = ["class.mem", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) { return ::missing(); } // cf-fail
  static int missing(int x) { return x; }
};
int main() { return 42; }
