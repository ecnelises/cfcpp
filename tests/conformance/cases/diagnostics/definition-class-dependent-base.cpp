/* cf-test
purpose = "Skip dependent bases when looking up a non-dependent call."
clauses = ["class.mem", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A : T {
  int f(T t) {
    int n = t;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }
