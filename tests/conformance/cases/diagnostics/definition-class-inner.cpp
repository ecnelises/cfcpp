/* cf-test
purpose = "Exclude members of a nested class from the enclosing scope."
clauses = ["class.mem", "class.nest"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  struct N {
    static int missing(int x) { return x; }
  };
  int f(T x) {
    int n = x;
    return missing(n); // cf-fail
  }
};
int main() { return 42; }
