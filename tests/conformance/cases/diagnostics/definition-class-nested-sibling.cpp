/* cf-test
purpose = "Exclude names local to another member of the outer class."
clauses = ["class.nest"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  struct N {
    int g() {
      int m = 42;
      return missing(m); // cf-fail
    }
  };
  int f(T x) { return x; }
  int h() {
    int missing = 0;
    return missing;
  }
};
int main() { return 42; }
