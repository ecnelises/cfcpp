/* cf-test
purpose = "Check the body following a noexcept specification."
clauses = ["class.mem", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) noexcept(true) {
    int n = x;
    return missing(n); // cf-fail
  }
};
int main() { return 42; }
